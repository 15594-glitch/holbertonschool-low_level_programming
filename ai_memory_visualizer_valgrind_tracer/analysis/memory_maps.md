# Cartographie mémoires et analyse critique

- **Dépôt :** `holbertonschool-low_level_programming`
- **Répertoire :** `ai_memory_visualizer_valgrind`
- **Fichier :** `analysis/memory_maps.md`
- **Options de compilation :** `-Wall -Wextra -Werror -pedantic -std=gnu89`

## Programme 1 : `programs/aliasing_example.c`

### 1. Compilation et exécution sans Valgrind
- **Commande :** `make`
- **Comportement observé :** `make` échoue, il s'agit d'une erreur détectée par le compilateur à l'éxécution, erreur
de type (*use-after-free*). Une fois compilé et exécuté sans Valgrind, la variable `a` (qui pointe vers l'adresse du tableau alloué sur le *heap* via la fonction `make_numbers`, appelée dans `main` et assignée à la ligne 30) est libérée à la ligne 38 avec `free()`.

### 2. Mémoire, durée de vie, aliasing et responsabilité
- **Pile (*stack*) et tas (*heap*) :** les pointeurs `a` et `b` sont déclarés dans `main` sur la pile, tandis que le tableau alloué par `make_numbers` réside sur le *heap*.
- **Responsabilité (*ownership*) et durée de vie :** `a` reçoit l'adresse du bloc alloué et porte la responsabilité de sa libération ; l'appel à `free(a)` à la ligne 38 met fin à la durée de vie de ce bloc sur le *heap*.
- **Aliasing et pointeur pendant :** la même adresse avait été copiée dans `b` (pointeur déclaré ligne 20 dans `main`), créant un alias vers le même bloc sur le *heap*. Après `free(a)`, `b` existe toujours sur la pile mais devient un pointeur pendant (*dangling pointer*).
- **Accès invalides :** la réutilisation de `b` aux lignes 40 (colonne 5), 42 (colonne 36) lors des appels à `printf()`, et 44 (colonne 6) lors de l'affectation d'une valeur provoque un *use-after-free*, soit un comportement indéfini (*undefined behavior*) pouvant causer une erreur de segmentation selon l'état du *heap* donc un risque de corrompre des méta data se trouvant dans la heap.

### 3. Revue critique de l'IA
- **Diagnostic et limite de l'IA :** l'IA repère bien le *use-after-free* lié à la réutilisation de `b` après `free(a)` sur les accès signalés, mais omet la ligne 40 (colonne 5).
- **Correction apportée :** j'ai inclus la ligne 40 parmi les accès invalides via `b`, et précisé la durée de vie du bloc sur le *heap*, l'aliasing et l'état de pointeur pendant de `b`.

## Programme 2 : `programs/stack_example.c`

### 1. Compilation et exécution sans Valgrind
- **Commande :** `make`
- **Comportement observé :** `make` réussit la compilation sans erreur et produit l'exécutable. À l'exécution sans Valgrind, `main` appelle `walk_stack`, qui appelle `dump_frame("enter", depth)`, puis s'appelle elle-même récursivement tant que `depth < max_depth`, avant d'appeler `dump_frame("exit", depth)` au retour. Chaque appel crée un nouveau cadre d'exécution (*stack frame*) sur la pile (*stack*).

### 2. Mémoire, durée de vie, stack overflow et gestion de la mémoire
- **Pile (*stack*) :** chaque appel à `walk_stack` empile un nouveau cadre contenant ses paramètres et sa variable locale `marker` ; chaque appel à `dump_frame` crée brièvement son propre cadre (`local_int`, `local_buf`, `p_local`), qui est dépilé dès le retour de `dump_frame`.
- **Durée de vie et gestion de la mémoire :** la mémoire de la pile est gérée automatiquement : les variables locales vivent pendant l'exécution de leur fonction et leur espace est libéré au retour de l'appel, sans `malloc` ni `free`.
- **Risque de dépassement de pile (*stack overflow*) :** si `max_depth` est très grand (ou si la condition d'arrêt n'est jamais atteinte), la récursion empile de nombreux cadres sur la pile sans limite explicite liée à la taille de la pile, ce qui peut provoquer un *stack overflow* et corrompre la pile.
- **Accès invalides :** un dépassement de pile n'est pas détecté à la compilation par le compilateur et peut provoquer une erreur de segmentation (*segmentation fault*) à l'exécution.

### 3. Revue critique de l'IA
- **Diagnostic et limite de l'IA :** l'IA repère bien le risque du dépassement de pile si la valeur conditionelle `max_depth` est abusivement grand.

