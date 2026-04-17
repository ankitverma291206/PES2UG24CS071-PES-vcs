#include "commit.h"
#include "index.h"
#include "tree.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <time.h>

// ─── PROVIDED MINIMAL IMPLEMENTATIONS ─────────────────────────────────────

int commit_serialize(const Commit *commit, void **data_out, size_t *len_out) {
    char buf[8192];

    char tree_hex[HASH_HEX_SIZE + 1];
    hash_to_hex(&commit->tree, tree_hex);

    int n = snprintf(buf, sizeof(buf),
        "tree %s\n"
        "author %s %llu\n"
        "committer %s %llu\n\n"
        "%s",
        tree_hex,
        commit->author, (unsigned long long)commit->timestamp,
        commit->author, (unsigned long long)commit->timestamp,
        commit->message
    );

    *data_out = malloc(n);
    memcpy(*data_out, buf, n);
    *len_out = n;
    return 0;
}

int head_update(const ObjectID *new_commit) {
    FILE *f = fopen(".pes/refs/heads/main", "w");
    if (!f) return -1;

    char hex[HASH_HEX_SIZE + 1];
    hash_to_hex(new_commit, hex);

    fprintf(f, "%s\n", hex);
    fclose(f);
    return 0;
}

int commit_walk(void (*callback)(const ObjectID*, const Commit*, void*), void *ctx) {
    printf("(log not fully implemented yet)\n");
    return 0;
}

// ─── YOUR FUNCTION ───────────────────────────────────────────────────────

int object_write(ObjectType type, const void *data, size_t len, ObjectID *id_out);

int commit_create(const char *message, ObjectID *commit_id_out) {
    ObjectID tree_id;
    tree_from_index(&tree_id);

    Commit c;
    memset(&c, 0, sizeof(c));

    c.tree = tree_id;
    strcpy(c.author, pes_author());
    c.timestamp = time(NULL);
    strcpy(c.message, message);

    void *data;
    size_t len;
    commit_serialize(&c, &data, &len);

    object_write(OBJ_COMMIT, data, len, commit_id_out);
    free(data);

    head_update(commit_id_out);

    return 0;
}
