**English** | [Português (Brasil)](SECURITY.pt-BR.md)

# Security Policy

## Project status

Hurtip Random is experimental software under development.

No long-term security support is currently guaranteed.

## Security limitations

The library uses std::mt19937_64, a non-cryptographic
pseudo-random number generator.

Do not use this library for:

- Password generation.
- Cryptographic keys.
- Authentication tokens.
- Session identifiers.
- Security-sensitive randomness.

Automatic seeding does not make the generator
cryptographically secure.

## Reporting vulnerabilities

If you discover a potential vulnerability, use GitHub's
private vulnerability reporting feature when available:

https://github.com/hurtip/random/security

If private reporting is unavailable, request a private
communication channel without publishing sensitive details.

Include:

- A description of the issue.
- Steps to reproduce it.
- The affected version or commit.
- The operating system and compiler.
- The potential impact.

## General bugs

Non-security bugs can be reported through GitHub Issues:

https://github.com/hurtip/random/issues

## Responsible disclosure

Avoid publicly disclosing sensitive vulnerability details
before maintainers have had an opportunity to investigate.
