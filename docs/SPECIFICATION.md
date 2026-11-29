# Tarros — Software Requirements Specification

> Offline. Secure. Relentless.

| Field | Value |
| --- | --- |
| Document version | 0.1.0 |
| Status | Draft — proposed baseline for maintainer review |
| Project | Tarros |
| Primary language | English |
| Initial platform | Linux (Ubuntu) |
| Distribution model | Open source; license pending confirmation |

## 1. Purpose and vision

Tarros is an offline desktop password manager intended to protect credentials using authenticated encryption, independent unlock stages, personalized symbolic alphabets and optional event-based authentication. The project is also a practical learning environment for C, modern C++, native graphical interfaces, systems programming and secure software engineering.

Its design must remain publicly reviewable. Security must not rely on the secrecy of its source code, file format, algorithms or event grammar. Features are objectives, not claims about an implemented or audited product.

## 2. Scope

### In scope

- Local creation, storage, retrieval, editing and deletion of credential records.
- Encrypted vaults, encrypted backups and offline password generation.
- Personalized symbolic presentation and a separate confidential reveal session.
- User-defined keyboard sequences and optional authentication events (text, pauses and mouse clicks initially).
- Linux desktop interface, runtime network isolation, automated testing and community contributions.

### Out of scope for the first stable release

Cloud storage and synchronization, remote accounts, telemetry, browser extensions, mobile clients, automatic network updates, global input monitoring, biometric recognition, custom cryptographic primitives and enterprise sharing. Windows and macOS are later targets, subject to platform-specific security validation.

## 3. Terminology

- **Primary secret:** passphrase granting access to the protected view.
- **Secondary secret:** independent passphrase required to decrypt confidential records.
- **Personal alphabet:** user-selected symbol mapping for presentation; never a cryptographic primitive.
- **Event credential:** canonical sequence of deliberately performed input events, optionally combined with the secondary secret.
- **Reveal trigger:** local shortcut that opens the secondary authentication prompt; not itself a security boundary.
- **Vault:** versioned authenticated encrypted file containing the user's records and protected configuration.
- **Alias:** independently generated symbolic label, not a substitution of confidential text.

## 4. User experience and security states

| State | Permitted operations | Transition |
| --- | --- | --- |
| LOCKED | Open or create vault; enter primary secret | Successful primary authentication -> PROTECTED |
| PROTECTED | Browse symbolic aliases; select entries; request secondary authentication | Reveal trigger -> secondary prompt; success -> REVEALED |
| REVEALED | Read and edit confidential entries; configure alphabet; request encrypted backup | Timeout, focus loss or explicit conceal -> PROTECTED; lock -> LOCKED |

A failed secondary attempt must not expose original data. Locking clears both sessions. Concealing clears secondary keys and decrypted records, to the extent technically possible, while preserving only the protected session. Closing, suspending or detecting a fatal security error locks the vault. State transitions and permitted operations must also be enforced in the application services, not only in widgets.

The protected view uses independently generated aliases by default. Exact character-by-character substitution of a password in this view would disclose structure and may allow reconstruction from known plaintext. Exact alphabet rendering is therefore permitted only after secondary unlock; it may be selected instead of ordinary text during that session. This is a deliberate security-oriented refinement of the original concept, pending maintainer approval.

## 5. Functional requirements

M = mandatory for v1.0; O = optional or experimental. All are planned, not implemented.

| ID | Priority | Requirement |
| --- | --- | --- |
| FR-001 | M | Create, open and lock a local vault without a network connection. |
| FR-002 | M | Configure and confirm independent primary and secondary passphrases. |
| FR-003 | M | Store title, URL, username, password and optional notes in encrypted records. |
| FR-004 | M | Create, read, update and delete records only in an authorized session. |
| FR-005 | M | Generate and customize a personal alphabet, with uniqueness and supported-character validation. |
| FR-006 | M | Browse opaque symbolic aliases in the protected view. |
| FR-007 | M | Open the secondary prompt using a configurable application-local keyboard sequence or accessible control. |
| FR-008 | M | Reveal ordinary text only following successful secondary authentication. |
| FR-009 | M | Permit exact symbolic rendering within the secondary session; reject or explicitly handle unsupported characters without silent data loss. |
| FR-010 | M | Automatically conceal or lock on configurable timeout and provide an immediate panic-lock shortcut. |
| FR-011 | M | Generate passwords using a cryptographically secure random source and configurable policies. |
| FR-012 | M | Export and restore authenticated encrypted backups without cloud services. |
| FR-013 | M | Change authentication secrets and alphabet after reauthentication; preserve data through atomic transactions. |
| FR-014 | O | Enroll, confirm, replay and change an event credential using text, waits and mouse clicks. |
| FR-015 | O | Provide a secure text-only alternative at enrollment for users who cannot reliably perform gestures or timed input. No hidden bypass after enrollment. |
| FR-016 | O | Support key holds, combinations, scrolling and coarse pointer gestures after usability and security evaluation. |
| FR-017 | O | Offer an explicitly enrolled offline recovery mechanism with a high-entropy recovery key. |
| FR-018 | M | Provide English UI strings and prepare them for future localization. |
| FR-019 | M | Support encrypted vault integrity checks and reject unsupported or corrupted formats. |

## 6. Event-based authentication (experimental)

The user defines an ordered sequence rather than relying on inferred typing biometrics. Example (fictional, not a recommended credential):

```text
TEXT("abc") -> WAIT(4–7 seconds) -> TEXT("X89") -> RIGHT_CLICK -> TEXT("@zK") -> SUBMIT
```

The initial grammar includes text, a deliberate wait represented by a publicly defined non-overlapping duration class, and local left/right clicks. Candidate timing classes are [2,4), [4,7), [7,10) seconds; ordinary inter-key timing is ignored unless it enters an explicitly defined pause-capture mechanism. The exact capture UX and boundary handling must be prototyped. Use a monotonic clock and a versioned, unambiguous binary encoding (type tags and lengths). Never record unrelated system input or store raw event traces.

If enabled, the canonical event sequence must be cryptographically bound to the secondary passphrase using an unambiguous, domain-separated encoding before key derivation. Verification must ultimately depend on authenticated decryption, not a Boolean flag or UI check. Enrollment must require successful repetition and explain tolerance, lockout risk and recovery options. Timing classes and event grammar are public; the chosen sequence is secret. Offline guesses do not require real-time waiting. Mouse or timing events provide limited additional entropy and do not constitute independent multi-factor authentication. Observed or recorded sequences can be replayed. Until analysis and testing are complete, this feature must remain experimental and must not be marketed as an established security improvement.

## 7. Security requirements

| ID | Requirement |
| --- | --- |
| SEC-001 | Use vetted cryptographic library primitives; do not implement custom ciphers or rely on substitution for secrecy. |
| SEC-002 | Derive separate password-based keys with Argon2id and independent random salts; benchmark and bound resource parameters. |
| SEC-003 | Encrypt and authenticate records using XChaCha20-Poly1305 through libsodium, with unique key/nonce pairs and authenticated format/context metadata. |
| SEC-004 | Use independent random data-encryption keys and key wrapping; primary unlock must not make the secondary key available or enable original-record decryption. |
| SEC-005 | Store no passphrases, event secrets, original records or reversible alphabet mappings in plaintext persistent storage. |
| SEC-006 | Use secure random generation for keys, salts, nonces and passwords; fail closed on errors. |
| SEC-007 | Minimize secret lifetime and copies; use secure buffers, explicit zeroization and memory locking where supported; document limits. |
| SEC-008 | Do not record secrets in logs, crash reports, analytics, test fixtures or diagnostics; disable sensitive dumps where feasible. |
| SEC-009 | Deny runtime network access in supported packaged deployments and minimize IPC, filesystem and portal permissions. |
| SEC-010 | No external URL launching, background synchronization, telemetry or automatic update requests. Clipboard export disabled by default; any future opt-in must disclose risks. |
| SEC-011 | Detect tampering, wrong keys, truncation and unsupported versions; never return unauthenticated plaintext. |
| SEC-012 | Bound untrusted lengths, KDF parameters, record counts and parser resource use; reject malformed files safely. |
| SEC-013 | Use restrictive filesystem permissions, atomic writes and crash-recovery procedures; do not create plaintext temporary files. |
| SEC-014 | Apply local retry throttling without claiming resistance to offline guessing or destructive lockout. |
| SEC-015 | Scope keyboard/mouse event capture to the focused authentication UI; clear input on cancel, failure, conceal and lock. |
| SEC-016 | Require independent review of the threat model, key hierarchy, event encoding and storage design before stable release. |
| SEC-017 | Publish signed releases and verify signatures through an offline-capable process; protect release credentials and CI dependencies. |
| SEC-018 | If recovery is implemented, explicitly document its alternative decryption path, protect it cryptographically and test it. |
| SEC-019 | Never claim protection against a fully compromised OS, privileged attacker, keylogger or screen recorder. |
| SEC-020 | Avoid leaking confidential record lengths and structure in aliases; document remaining file-size, count and access-pattern leakage. |

### Proposed key hierarchy (not a finalized protocol)

```text
Primary passphrase   -> Argon2id (salt A) -> KEK A -> unwrap DEK A
                                                   -> decrypt protected index
Secondary passphrase [+ event tokens]
                     -> Argon2id (salt B) -> KEK B -> unwrap DEK B
                                                   -> decrypt confidential records
                                                      and alphabet mapping
```

KEK = key-encryption key; DEK = data-encryption key. Require successful primary unlock before the application exposes the secondary unlock interface. The primary envelope may contain the secondary envelope, subject to formal review; each protection layer must be authenticated and context-bound. Only the necessary keys remain in each session. Independent secrets are essential; using the same secret undermines the separation. Exact serialization, associated data, nonce lifecycle, key rotation, backup compatibility and recovery must be specified in a separate cryptographic design document before implementation.

## 8. Threat model

| Threat | Planned mitigation | Residual risk |
| --- | --- | --- |
| Stolen vault file | Authenticated encryption; memory-hard KDF; strong independent secrets | Offline guessing; file size and metadata leakage |
| Access after primary unlock | Opaque aliases; secondary encryption key absent | Protected index and record count may be visible |
| Shoulder surfing | Symbolic aliases; short reveal timeout; panic lock | Observation during reveal or credential entry |
| Modified/corrupt vault | AEAD verification; strict parsing; atomic saves | Deletion and rollback to a valid old file may remain possible |
| Network exfiltration by Tarros | No network features; OS sandbox; minimal IPC | Host OS or other applications may transmit data |
| Memory inspection | Short secret lifetime; secure buffers; reduced copies | Privileged processes, GUI copies, swap/hibernation and crash artifacts |
| Input recording or replay | Local event capture; no traces; optional event credential | Captured sequences remain replayable |
| Malicious dependencies or builds | Review, pinned dependencies, CI controls, signed releases | Supply-chain compromise remains possible |
| Forgotten secrets | Documented backup and optional recovery | Permanent loss if no valid recovery mechanism exists |

Trusted assumptions: a supported, reasonably trusted OS and hardware; legitimate installation; user protects secrets and backups. No claim of protection against malware with full access to the device. The model must be revised for each supported OS and new integration.

## 9. Non-functional requirements

| ID | Requirement / verification target |
| --- | --- |
| NFR-001 | Runtime must operate without internet access; core operations tested in a network-denied environment. |
| NFR-002 | Maintain clear C/C++ boundaries, deterministic tests and documented public interfaces. |
| NFR-003 | Use standard C17 and C++20; Linux support first; document supported toolchains. |
| NFR-004 | Handle at least 1,000 synthetic credential records in usability and storage tests; benchmark on a documented reference machine. |
| NFR-005 | Benchmark KDF latency and memory consumption; approve minimum parameters separately from UI responsiveness targets. |
| NFR-006 | Preserve previous valid vault on interrupted writes; test power-loss/crash simulations and backup restoration. |
| NFR-007 | Provide keyboard navigation, understandable errors and non-color-only status cues. |
| NFR-008 | Build and test in CI, run compiler warnings, sanitizers, static analysis and parser fuzzing; document exceptions. |
| NFR-009 | English documentation, comments, public issues, pull requests and commit messages. |
| NFR-010 | No real credentials in public repositories, demos, screenshots or CI artifacts. |

## 10. Proposed architecture

```mermaid
flowchart TD
    UI[Qt Widgets UI - C++] --> APP[Application services - C++]
    APP --> AUTH[Session and event authentication - C++]
    APP --> ALPHA[Alphabet and alias engine - C++]
    APP --> VAULT[Vault and storage - C++]
    AUTH --> CORE[Security core - C17]
    VAULT --> CORE
    CORE --> SODIUM[libsodium]
    VAULT --> FILE[(Encrypted local vault)]
```

C17: small, auditable interfaces for random generation, KDF, AEAD and secure buffers; explicit sizes and error codes; C ABI exposed through headers with C++ linkage guards. C++20: RAII resource wrappers, domain types, session state machine, event normalization, storage orchestration and GUI. Avoid unnecessary inheritance and secret-bearing string copies. The GUI must never own long-lived cryptographic keys. Keep core tests independent of Qt. Platform-specific isolation belongs in packaging and a narrow platform adapter, not a claim made by an application flag.

| Component | Proposed technology |
| --- | --- |
| Build | CMake; Ninja or Make |
| GUI | Qt 6 Widgets |
| Cryptography | libsodium |
| Tests | CTest; GoogleTest for C++ and C API integration |
| Diagnostics | GCC/Clang, GDB, ASan, UBSan, static analysis, fuzzing |
| Linux distribution | Flatpak with no network permission; review portals, IPC and filesystem access |
| Repository | GitHub, GitHub Actions, issues and pull requests |

Tool choices and dependency versions must be reviewed for availability, licensing and maintenance before implementation. Runtime offline isolation is distinct from developer/CI dependency downloads.

## 11. Storage and data lifecycle

Use a versioned binary envelope with explicit sizes, bounded KDF settings, random salts and nonces, authenticated context and separately protected payloads. The precise layout is TBD. Keep all credential fields and alphabet mappings in the secondary-protected payload. The primary-protected index holds opaque identifiers and aliases only. Do not store a plaintext record preview, URL, username or password. Use atomic replacement and restrictive permissions. Encrypted backups must carry necessary format metadata and be restorable without a network. Ordinary deletion does not guarantee physical erasure from SSDs, snapshots or backups; communicate this limitation.

## 12. Testing and acceptance

| Test | Requirement mapping | Pass criterion |
| --- | --- | --- |
| AT-001 | FR-001, SEC-009, NFR-001 | Create, edit, save and reopen in a network-denied deployment; monitor for outbound network attempts. |
| AT-002 | FR-002, FR-008, SEC-004 | Wrong secrets fail; primary-only session cannot decrypt secondary payload using its available material. |
| AT-003 | FR-005, FR-006, FR-009, SEC-020 | Alias view contains no original text or reversible mapping; exact rendering round-trips supported characters after secondary unlock. |
| AT-004 | FR-010, SEC-007 | Conceal/panic-lock removes displayed secrets and disposes of owned secure buffers; document remaining GUI/OS limitations. |
| AT-005 | FR-014, SEC-015 | Correct canonical event sequence unlocks when enabled; wrong order, missing event or incorrect timing class fails; outside-window events are ignored. |
| AT-006 | SEC-003, SEC-011, SEC-012 | Modified ciphertext, header, invalid sizes and truncated files fail safely; no plaintext returned. |
| AT-007 | FR-012, SEC-013, NFR-006 | Backup round-trip succeeds; interrupted save preserves a recoverable valid vault. |
| AT-008 | SEC-005, SEC-008, NFR-010 | Synthetic canary secrets are absent from persistent logs, temporary files and public test artifacts. |
| AT-009 | NFR-008 | CI runs unit/integration tests and sanitizers; malformed-vault fuzzing has no unresolved release-blocking findings. |
| AT-010 | FR-013, SEC-018 | Secret rotation and any enabled recovery path preserve records and enforce the documented key hierarchy. |

Use synthetic data only during development. Release requires a reviewed threat model and cryptographic design, reproducible test evidence, no unresolved critical/high vulnerabilities, signed artifacts, user-facing limitations and independent security review. Passing tests alone does not establish absolute security.

## 13. Development roadmap

| Milestone | Deliverable |
| --- | --- |
| M0 / v0.0.1 | Repository, specification, toolchain, C/C++ interoperability exercise |
| M1 / v0.1 | CMake targets, C API, C++ RAII basics, unit tests |
| M2 / v0.2 | Alphabet engine, Unicode policy and independent aliases |
| M3 / v0.3 | Reviewed crypto/storage design and libsodium integration |
| M4 / v0.4 | Encrypted vault, two-stage authentication and atomic storage |
| M5 / v0.5 | Experimental event grammar and capture/normalization tests |
| M6 / v0.6 | Qt interface, local shortcuts and session controls |
| M7 / v0.7 | Password generation, backup/restore and Linux sandbox |
| M8 / v0.9 | Hardening, fuzzing, benchmarks, independent review |
| M9 / v1.0 | Stable release only if acceptance and security gates pass |

No fixed delivery dates. Each module is developed through a design explanation, small implementation, tests, review and commit. Experimental event credentials may remain disabled in v1.0 if not validated.

## 14. Open-source and branding policy

Public GitHub repository: `tarros`. English is the common language. Use feature branches, reviewed pull requests, protected main branch where supported, automated tests and private vulnerability reporting. GPL-3.0 is proposed; confirm license and dependency compatibility before publishing code. Use an original red hunting-dog emblem, not a direct copy of an existing anime character. Brand/name availability, artwork, patent landscape and freedom to operate have not been verified. No claim of novelty, patent clearance or trademark ownership is made.

## 15. Open design decisions

- Approve the alias-only protected view versus the original exact-substitution display (which weakens confidentiality).
- Confirm GPL-3.0 license and supported platform versions.
- Finalize vault format, key hierarchy, KDF bounds, event capture grammar and recovery policy.
- Set default timeout values; proposed 30 seconds for reveal and 5 minutes for full inactivity lock, subject to usability tests.
- Decide which accessibility alternatives and experimental event types are released.
- Verify name availability and commission/create original logo assets.
- Define independent security review process and release criteria ownership.

## 16. Technical references

- [libsodium — password hashing](https://doc.libsodium.org/password_hashing/default_phf)
- [libsodium — authenticated encryption](https://doc.libsodium.org/secret-key_cryptography/aead)
- [Flatpak — sandbox permissions](https://docs.flatpak.org/en/latest/sandbox-permissions.html)
- [GitHub — contributing to open source](https://docs.github.com/en/get-started/exploring-projects-on-github/contributing-to-open-source)
- [GitHub — repository security policy](https://docs.github.com/en/code-security/how-tos/report-and-fix-vulnerabilities/configure-vulnerability-reporting/add-security-policy)
