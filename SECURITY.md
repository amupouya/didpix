# Security reporting

[Report a vulnerability privately](https://github.com/amupouya/didpix/security/advisories/new)
using a signed-in GitHub account. This route sends the report to the repository
maintainers for private review. You can also open the repository's **Security**
tab and choose **Report a vulnerability**.

Please keep suspected vulnerabilities, sensitive inputs and reproductions
out of public issues, discussions and pull requests.

## What helps us investigate

- The affected commit or tag, component and public operation.
- OS, compiler, build options and relevant codec or model runtime versions.
- The expected behavior, observed impact and smallest safe way to reproduce it.
- Whether the problem requires a specific backend, file type or input size.

Remove credentials, personal information, proprietary data and private paths.
Use a small synthetic example when possible. If the original input cannot be
shared safely, describe the conditions needed to trigger the issue.

## Scope

This repository contains the native DidPix C++ library and application
libraries. The current development branch is `main`. Include the exact
revision you tested. For ordinary correctness, performance or documentation
problems, use the [public issue forms](https://github.com/amupouya/didpix/issues/new/choose).
