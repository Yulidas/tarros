# Security Policy

## Development status

Tarros is a design-stage project. No supported production releases exist. Do not store real secrets in any prototype.

## Reporting a vulnerability

Once the public repository is created and private vulnerability reporting is enabled, use its GitHub Security tab to report suspected vulnerabilities privately. If that channel is unavailable, request a private reporting channel without revealing the vulnerability publicly. Never include real credentials, keys or confidential vault files.

Include the affected version or commit, a description, impact, reproduction steps using synthetic data, and any proposed mitigation. Coordinated disclosure timelines will be agreed case by case; no response-time guarantee is currently defined.

## Security boundaries

Tarros is designed for a reasonably trusted operating system. It does not promise protection from privileged malware, keyloggers, screen recorders, physical coercion or every form of memory inspection. Symbolic alphabets are not encryption; event sequences are experimental and replayable if observed. See the [specification](docs/SPECIFICATION.md) for the proposed threat model.

Stable releases require review, security testing and a documented release process. This policy will be updated when implementation and supported releases exist.
