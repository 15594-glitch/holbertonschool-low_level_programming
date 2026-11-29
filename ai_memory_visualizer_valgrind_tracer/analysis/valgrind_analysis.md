## Programme 1 : `programs/aliasing_example`

- **Commande Valgrind exécutée :** `valgrind --show-leak-kinds=all ./aliasing_example`
- **Synthèse observée :** `ERROR SUMMARY: 3 errors from 3 contexts` ; `HEAP SUMMARY: in use at exit: 0 bytes in 0 blocks` (`2 allocs, 2 frees, 1,044 bytes allocated`, aucune fuite mémoire).

### Erreurs 1.1 à 1.3 — Accès à un bloc du tas libéré via l'alias `b`
- **Type d'erreur :** `Invalid read` / `Invalid write` (3 erreurs dans 3 contextes distincts signalées sur un bloc déjà libéré, incluant l'écriture `wrote b[3]=1234` à un décalage de 12 octets).
- **Faute mémoire précise :** `use-after-free` (accès à une mémoire après la fin de sa durée de vie suite à `free()`).
- **Objet mémoire concerné :** Bloc de **20 octets** alloué sur le *heap* via `malloc` dans `make_numbers` (appelée depuis `main`), pointé initialement par `a` puis copié dans l'alias `b` sur la pile, et libéré par `free()` dans `main`.
- **Violation de durée de vie ou mauvaise utilisation :** L'appel à `free()` dans `main` met fin à la durée de vie du bloc de 20 octets sur le *heap* et rend la mémoire à l'allocateur. Le pointeur `b` (déclaré sur la pile) reste présent et devient un pointeur pendant (*dangling pointer*). Réutiliser `b` après `free()` (notamment l'écriture à 12 octets dans le bloc correspondant à `b[3]=1234`) opère sur un objet dont la durée de vie est terminée, ce qui constitue un *use-after-free* et un comportement indéfini.
- **Vérification (code et memory map de la Tâche 1) :** Le code montre l'allocation via `make_numbers`, l'aliasing entre `a` et `b`, la libération par `free(a)` dans `main` puis la réutilisation de `b` ; la *memory map* de la Tâche 1 situe `a` et `b` sur la pile et le bloc de 20 octets sur le *heap*.

---

# Programme 2 :`programs/stack_example`

- **Commande Valgrind exécutée :** `valgrind --show-leak-kinds=all ./stack_example`
- **Synthèse observée :** `ERROR SUMMARY: 0 errors from 0 contexts` ; `HEAP SUMMARY: in use at exit: 0 bytes in 0 blocks` (`1 allocs, 1 frees, 1,024 bytes allocated`, aucune fuite mémoire).

## Observation — Comparaison entre le constat Valgrind (`0 errors`) et le `stack overflow` potentiel

- **Type d'erreur :** Aucune erreur signalée par Valgrind (`0 errors from 0 contexts` ; pas de `Invalid read`, pas de `Invalid write`, pas de `Use of uninitialised value`, pas de fuite mémoire). Valgrind n'a donc pas détecté l'erreur potentielle de `stack overflow` décrite pour `stack_example`.
- **Faute mémoire précise :** Risque potentiel de `stack overflow` (dépassement de la limite de pile en cas de récursion trop profonde), non matérialisé et non relevé par Valgrind sur cette exécution.
- **Objet mémoire concerné :** Cadres de pile (*stack frames*) de `walk_stack` (`&marker`) et `dump_frame` (`local_int`, `p_local`, `local_buf`) sur les profondeurs `0` à `3`, ainsi que le bloc de `1,024` octets alloué et libéré sur le *heap*.
- **Violation de durée de vie ou mauvaise utilisation :** Sur l'exécution observée, aucune violation de durée de vie ni aucun dépassement de pile ne se produit : chaque cadre est empilé à `[enter]` et libéré automatiquement au retour `[exit]`, et l'unique allocation sur le *heap* (`1,024` octets) est bien libérée (`1 allocs, 1 frees`). La faille potentielle de `stack overflow` identifiée dans l'analyse ne survient que si `max_depth` devient très grand ou si la condition d'arrêt n'est pas atteinte, ce qui n'est pas déclenché ici et n'apparaît donc pas dans le rapport Valgrind.
- **Vérification (code et memory map de la Tâche 1) :** La sortie montre la descente régulière des adresses de pile à chaque profondeur (`&local_int` : `0x1ffefff9d4` -> `0x1ffefff9a4` -> `0x1ffefff974` -> `0x1ffefff944` ; `&marker` : `0x1ffefffa0c` -> `0x1ffefff9dc` -> `0x1ffefff9ac` -> `0x1ffefff97c`) puis le retour aux mêmes adresses lors des `[exit]`. Cela confirme l'empilement et le dépilement normal des *stack frames* sur 4 niveaux sans dépassement, en accord avec le code et la carte mémoire de la Tâche 1.
