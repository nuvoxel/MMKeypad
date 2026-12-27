# Security policy

## Reporting a vulnerability

Please do not open a public issue or discussion for a security problem.

Report it privately through GitHub: on this repository open **Security →
Report a vulnerability**
(<https://github.com/nuvoxel/MMKeypad/security/advisories/new>). If you cannot
use that, use the contact form at <https://nuvoxel.com/contact> and say it is a
security report.

Include the board and firmware or driver version, what an attacker can do, and
the steps to reproduce it. We will acknowledge the report, tell you what we
find, and credit you in the fix unless you ask us not to.

## Supported versions

Fixes go into the next release. Only the latest
[release](https://github.com/nuvoxel/MMKeypad/releases) is supported.

## What to keep in mind

MMKeypad is a device for a trusted home network. The keypad listens on TCP
`:6700` for its Control4 driver. That link is pinned to one controller (see
*Peer pinning* in [PROTOCOL.md](PROTOCOL.md)) but carries no credentials, so
do not expose it to the internet or to an untrusted network. The on-screen
updater labels a release as official or unofficial from its signature but does
not refuse an unsigned one, so a fork can ship its own builds. Both are design
choices, and discussion of them is welcome in public. This policy is for
something worse: remote code execution, a release wrongly shown as official,
leaked credentials, or a way in from outside the local network.
