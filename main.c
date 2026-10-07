#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
  const uid_t non_root_uid = 65534;
  char line[256];
  FILE *uid_map;

  uid_map = fopen("/proc/self/uid_map", "r");
  if (uid_map == NULL) {
    perror("fopen /proc/self/uid_map");
    return 1;
  }

  printf("/proc/self/uid_map:\n");
  while (fgets(line, sizeof(line), uid_map) != NULL) {
    fputs(line, stdout);
  }
  fflush(stdout);

  if (ferror(uid_map)) {
    perror("read /proc/self/uid_map");
    fclose(uid_map);
    return 1;
  }
  fclose(uid_map);

  if (getuid() != 0 || geteuid() != 0) {
    fprintf(stderr, "test must start as uid 0 (uid=%u, euid=%u)\n",
            (unsigned int)getuid(), (unsigned int)geteuid());
    return 1;
  }

  if (setuid(non_root_uid) != 0) {
    perror("setuid");
    return 1;
  }

  if (getuid() != non_root_uid || geteuid() != non_root_uid) {
    fprintf(stderr, "setuid did not switch to uid %u (uid=%u, euid=%u)\n",
            (unsigned int)non_root_uid, (unsigned int)getuid(),
            (unsigned int)geteuid());
    return 1;
  }

  printf("success, geteuid(): %u\n", geteuid());
  return 0;
}
