/* Copyright (c) 2026 Arista Networks, Inc.  All rights reserved.
 * Arista Networks, Inc. Confidential and Proprietary.
 */

#define _DEFAULT_SOURCE
#include <errno.h>
#include <grp.h>
#include <pwd.h>
#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
  const char *username = "nobody";
  struct passwd *user;

  errno = 0;
  user = getpwnam(username);
  if (user == NULL) {
    if (errno != 0) {
      perror("getpwnam nobody");
    } else {
      fprintf(stderr, "user nobody does not exist\n");
    }
    return 1;
  }
  const uid_t uid = user->pw_uid;
  const gid_t gid = user->pw_gid;
  printf("drop privileges to %s: uid=%u, gid=%u\n", username,
         (unsigned int)uid, (unsigned int)gid);
  fflush(stdout);

  if (getuid() != 0 || geteuid() != 0 || uid == 0 || gid == 0) {
    fprintf(stderr, "test requires root and a non-root target user/group\n");
    return 1;
  }
  if (setgroups(0, NULL) != 0) {
    perror("setgroups");
    return 1;
  }
  if (setgid(gid) != 0) {
    perror("setgid");
    return 1;
  }
  if (setuid(uid) != 0) {
    perror("setuid");
    return 1;
  }
  if (getuid() != uid || geteuid() != uid || getgid() != gid ||
      getegid() != gid || getgroups(0, NULL) != 0) {
    fprintf(stderr, "user, group, or supplementary groups did not change\n");
    return 1;
  }
  printf("success: dropped privileges to %s\n", username);
  return 0;
}
