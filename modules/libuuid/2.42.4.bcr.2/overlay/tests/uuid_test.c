/* Round-trips a generated UUID through the functions that util-linux and
 * macOS both provide. On macOS it also uses uuid_string_t, which only the
 * SDK's <uuid/uuid.h> declares, so it does not compile if that header is
 * shadowed. */
#include <stdio.h>
#include <string.h>
#include <uuid/uuid.h>

#ifdef __APPLE__
typedef uuid_string_t uuid_text;
#else
typedef char uuid_text[37];
#endif

int main(void) {
  uuid_t id, parsed;
  uuid_text text;

  uuid_generate(id);
  if (uuid_is_null(id)) {
    fprintf(stderr, "uuid_generate returned the null UUID\n");
    return 1;
  }
  uuid_unparse_lower(id, text);
  if (strlen(text) != 36) {
    fprintf(stderr, "unexpected UUID string: %s\n", text);
    return 1;
  }
  if (uuid_parse(text, parsed) != 0 || uuid_compare(id, parsed) != 0) {
    fprintf(stderr, "%s did not round-trip\n", text);
    return 1;
  }
  printf("%s\n", text);
  return 0;
}
