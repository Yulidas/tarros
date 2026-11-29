<p align="center">
  <img src="assets/branding/tarros-logo.png"
       alt="Tarros Logo"
       width="180">
</p>

<h1 align="center">TARROS</h1>

<p align="center">
  <strong>Offline. Secure. Relentless.</strong>
</p>

# Tarros

**Offline. Secure. Relentless.**

Tarros is an open-source desktop password manager project designed around offline operation, layered cryptographic protection, personalized symbolic alphabets and experimental event-based authentication, built with C and modern C++.

> **Development status:** Planning and design. No functional vault or audited security implementation exists yet. Do not use Tarros to store real credentials.

## Project goals

- Keep credentials local, with no runtime network access in supported deployments.
- Separate the protected browsing session from the confidential reveal session using independent cryptographic keys.
- Provide a customizable symbolic interface without relying on substitution as encryption.
- Explore authentication credentials combining text, deliberate pauses and local input events.
- Build a readable, testable and publicly reviewable codebase for learning and collaboration.

## Planned technology

C17, C++20, CMake, Qt 6 Widgets, libsodium, CTest and GitHub Actions. Linux is the initial target; Windows and macOS are future targets.

## Documentation

- [Software Requirements Specification](docs/SPECIFICATION.md)
- [Contributing](CONTRIBUTING.md)
- [Security policy](SECURITY.md)

## Getting started

Implementation has not started. The first milestone will establish a minimal C/C++ build, an interoperability exercise and automated tests. Installation and build instructions will be added when the corresponding code exists.

## Contributing

Design feedback, threat-model review, documentation and test proposals are welcome. Please use English in public project communications. See the contribution and security policies before submitting changes or reporting security findings.

## License and branding

GPL-3.0 is proposed but not yet confirmed. A license file must be added before distributing the source as open source. The planned visual identity is an original red hunting-dog emblem; artwork is not yet available.
