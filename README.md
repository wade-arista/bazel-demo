# Bazel fakeroot demo

This Linux-only `cc_test` starts with uid and gid 0 through Bazel's `requires-fakeroot` tag, calls `setuid(65534)`, and checks that both the real and effective uid changed to the non-root uid.

Run it with `bazelisk test //:setuid_test`.

`bazelisk test //:drop_privileges_test --test_output=all` looks up the `nobody` account, prints its UID and GID, clears supplementary groups, and calls `setgid` followed by `setuid`. It checks that the real and effective user and group IDs changed and that no supplementary groups remain. This exercises a typical privilege drop and reports the first failing operation. An account in `/etc/passwd` does not guarantee its IDs are mapped in the sandbox's user namespace.

On the local Linux host with Bazel 9.3.3, `nobody` resolves to UID/GID 65534. The privilege-drop test fails at `setgroups` with `Operation not permitted`; the original `setuid_test` fails at `setuid` with `Invalid argument` and prints a UID map containing only UID 0. These failures are the behavior this demo reproduces.
