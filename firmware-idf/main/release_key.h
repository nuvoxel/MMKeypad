// The public half of NuVoxel's release signing key (ECDSA P-256).
// Releases whose manifest.json.sig verifies against it are shown as official;
// others install only after a confirmation. The private key never leaves the
// maintainer's machine. See nv_update's docs/RELEASING.md.
#pragma once
#define NUVOXEL_RELEASE_PUBKEY \
    "-----BEGIN PUBLIC KEY-----\n" \
    "MFkwEwYHKoZIzj0CAQYIKoZIzj0DAQcDQgAE4QFFE5OtgMdnBgkVmN/VS/e3ySve\n" \
    "Y5CDYlgEnOkPpzuNjoC9vM/aMTlHZmULwdwna6jTSpNfuVgzlNMTFG2MTg==\n" \
    "-----END PUBLIC KEY-----\n"
