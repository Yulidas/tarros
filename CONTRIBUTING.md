# Contributing to Tarros

Tarros welcomes constructive contributions in English. The project is currently in its design phase.

1. Read the [specification](docs/SPECIFICATION.md) and check existing issues.
2. Discuss substantial design changes before implementation, especially authentication, file formats and cryptography.
3. Fork the repository and create a focused feature branch once the repository is published.
4. Use clear English commit messages; include tests and documentation for behavior changes.
5. Open a pull request explaining the rationale, testing evidence and security implications. Do not include real credentials or sensitive data.

Use C17 for the security-core interfaces and C++20 for application code. Follow repository style and testing rules as they are introduced. Do not implement custom cryptographic primitives. Public issues are for ordinary bugs and proposals; suspected security vulnerabilities must follow [SECURITY.md](SECURITY.md).

Maintainer review and passing CI checks will be required before merging implementation changes. Contribution licensing must be settled before accepting code contributions; the proposed project license is GPL-3.0.
