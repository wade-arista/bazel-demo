# Bazel fakeroot demo

This Linux-only `cc_test` starts with uid and gid 0 through Bazel's `requires-fakeroot` tag, calls `setuid(65534)`, and checks that both the real and effective uid changed to the non-root uid.

Run it with `bazelisk test //:setuid_test`.
