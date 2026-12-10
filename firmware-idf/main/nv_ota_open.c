/*
 * nv_ota_open.c — open-build OTA apply for ESP-IDF, through nv_update.
 *
 * The on-screen picker and the driver's Update Firmware hand us an asset URL,
 *   https://github.com/nuvoxel/MMKeypad/releases/download/<tag>/<image>-<ver>.bin
 * Releases from 2026.12 on carry a manifest.json (github.com/nuvoxel/nv-update):
 * for those we read the tag's manifest, check its signature (official or not,
 * logged; never refused), and install the build for this image with its sha256
 * checked as it streams in. Older releases have no manifest: for those we fall
 * back to the plain esp_https_ota download this file always did, so rolling back
 * to an old release keeps working.
 *
 * The T3 build uses nv_ota_t3.c instead.
 */
#include "nuvoxel_device.h"
#include "nv_update.h"
#include "release_key.h"
#include "device.h"           // device_fw_image_id
#include "esp_https_ota.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_system.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <string.h>
#include <stdio.h>

static const char *TAG = "nv_ota";

#ifndef NV_OTA_RELEASE_BASE
#define NV_OTA_RELEASE_BASE "https://github.com/nuvoxel/MMKeypad/releases"
#endif

static volatile bool s_up;

static bool healthy_cb(void *ctx) { (void)ctx; return s_up; }

static void status_cb(nv_update_state_t st, int pct, const char *msg, void *ctx)
{
  (void)ctx;
  if (st == NV_UPDATE_FAILED) ESP_LOGW(TAG, "update failed: %s", msg ? msg : "");
  else if (pct >= 0 && pct % 25 == 0) ESP_LOGI(TAG, "%s (%d%%)", msg ? msg : "", pct);
}

void nv_ota_init(void)
{
  nv_update_config_t cfg = {
      .release_base = NV_OTA_RELEASE_BASE,
      .image = device_fw_image_id(),
      .official_pubkey_pem = NUVOXEL_RELEASE_PUBKEY,
      .status = status_cb,
      .healthy = healthy_cb,
  };
  nv_update_init(&cfg);
}

void nv_ota_mark_up(void) { s_up = true; }

// ".../download/<tag>/<asset>" -> <tag>
static bool tag_from_url(const char *url, char *tag, size_t n)
{
  const char *p = strstr(url, "/download/");
  if (!p) return false;
  p += strlen("/download/");
  const char *e = strchr(p, '/');
  if (!e || e == p || (size_t)(e - p) >= n) return false;
  memcpy(tag, p, e - p);
  tag[e - p] = '\0';
  return true;
}

static nv_err_t legacy_apply(const char *url)
{
  esp_http_client_config_t http = {
      .url = url,
      .crt_bundle_attach = esp_crt_bundle_attach,
      .keep_alive_enable = true,
      .timeout_ms = 30000,
      // GitHub answers an asset URL with a ~950-character signed redirect; the
      // default 512-byte buffers cannot hold it (see nv_update's open_follow()).
      .buffer_size = 4096,
      .buffer_size_tx = 4096,
  };
  esp_https_ota_config_t ota = { .http_config = &http };
  ESP_LOGI(TAG, "OTA (no manifest) <- %s", url);
  esp_err_t err = esp_https_ota(&ota);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "OTA failed: %s", esp_err_to_name(err));
    return NV_ERR_HTTP;
  }
  ESP_LOGI(TAG, "OTA image written; restarting into it");
  esp_restart(); /* does not return */
  return NV_OK;
}

nv_err_t nv_ota_apply(const char *url, const char *sha256)
{
  (void)sha256;   // the manifest carries it
  if (!url || !url[0]) return NV_ERR_ARG;

  char tag[48];
  if (tag_from_url(url, tag, sizeof(tag))) {
    nv_release_t rel;
    nv_update_err_t err = {0};
    if (nv_update_check(tag, &rel, &err)) {
      ESP_LOGW(TAG, "installing %s (%s release, sha256 %.16s...)", rel.version,
               rel.signed_official ? "official" : "UNOFFICIAL", rel.sha256);
      if (!nv_update_install(&rel, true, &err)) {
        ESP_LOGE(TAG, "install failed (%s): %s", err.code, err.msg);
        return NV_ERR_HTTP;
      }
      // nv_update restarts into the new image now (no idle gate on a keypad).
      for (;;) vTaskDelay(pdMS_TO_TICKS(1000));
    }
    const char *code = err.code ? err.code : "";
    if (strcmp(code, "no_release") != 0) {
      ESP_LOGE(TAG, "release %s: %s (%s)", tag, err.msg, code);
      return !strcmp(code, "bad_manifest") ? NV_ERR_PARSE : NV_ERR_HTTP;
    }
    ESP_LOGI(TAG, "release %s has no manifest: installing it the old way", tag);
  }
  return legacy_apply(url);
}
