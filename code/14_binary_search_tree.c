#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left;
    struct Node *right;
} Node;

bool bst_insert(Node **root, int key)
{
    while (*root != NULL) {
        if (key == (*root)->key) return false; /* 本实现不保存重复键。 */
        root = key < (*root)->key ? &(*root)->left : &(*root)->right;
    }
    *root = malloc(sizeof **root);
    if (*root == NULL) return false;
    **root = (Node){key, NULL, NULL};
    return true;
}

Node *bst_find(Node *root, int key)
{
    while (root != NULL && root->key != key) {
        root = key < root->key ? root->left : root->right;
    }
    return root;
}

bool bst_remove(Node **root, int key)
{
    while (*root != NULL && (*root)->key != key) {
        root = key < (*root)->key ? &(*root)->left : &(*root)->right;
    }
    if (*root == NULL) return false;
    Node *removed = *root;
    if (removed->left == NULL) *root = removed->right;
    else if (removed->right == NULL) *root = removed->left;
    else {
        /* 两个孩子：用右子树最小键覆盖，再删除该后继节点。 */
        Node **successor = &removed->right;
        while ((*successor)->left != NULL) successor = &(*successor)->left;
        removed->key = (*successor)->key;
        Node *old = *successor;
        *successor = old->right;
        free(old);
        return true;
    }
    free(removed);
    return true;
}

void bst_destroy(Node *root)
{
    if (root == NULL) return;
    bst_destroy(root->left);
    bst_destroy(root->right);
    free(root);
}

int main(void)
{
    Node *root = NULL;
    int keys[] = {5, 3, 7, 2, 4, 6, 8};
    for (size_t i = 0; i < 7; ++i) {
        if (!bst_insert(&root, keys[i])) return EXIT_FAILURE;
    }
    printf("找到 6：%s\n", bst_find(root, 6) ? "是" : "否");
    bst_remove(&root, 5);
    printf("删除 5：%s\n", bst_find(root, 5) ? "失败" : "成功");
    bst_destroy(root);
    return EXIT_SUCCESS;
}
