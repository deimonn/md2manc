#!/usr/bin/env python

# Generates the named entity parser for md2manc

# Keep the `src/entities.json` file up-to-date with:
# https://html.spec.whatwg.org/entities.json

from sys import argv

import json

with open(argv[1]) as file:
    entity_map = json.load(file)

print('#include "md2manc.h"')
print('')
print('#include <stdio.h>')
print('#include <strings.h>')
print('')
print('/* LCOV_EXCL_START */')
print('')
print('int parse_named_entity(const char *entity)')
print('{')

for entity, definition in entity_map.items():
    if not entity.endswith(';'):
        continue

    print('    if (strcasecmp(entity, "' + entity + '") == 0) {')

    for cp in definition['codepoints']:
        print('        print_text("\\\\[u%04X]", ' + str(cp) + ');')

    print('        return 0;')
    print('    }')
    print('')

print('    return -1;')
print('}')
print('')
print('/* LCOV_EXCL_STOP */')
