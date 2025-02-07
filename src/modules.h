#ifndef MODULES_H
#define MODULES_H

#include "tofi.h"

bool execute_module(char *suggestion, char *query);
void add_module_suggestions(struct tofi *tofi, const char *restrict query,
                            struct string_ref_vec *filt);

#endif /* MKDIRP_H */
