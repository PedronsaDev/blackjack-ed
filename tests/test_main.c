#include "test_suites.h"

#include <stdlib.h>

int main(void) {
    SRunner *sr = srunner_create(carta_suite());
    srunner_add_suite(sr, pilha_suite());
    srunner_add_suite(sr, lista_suite());
    srunner_add_suite(sr, jogo_suite());

    srunner_run_all(sr, CK_VERBOSE);
    int falhas = srunner_ntests_failed(sr);
    srunner_free(sr);

    return (falhas == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
