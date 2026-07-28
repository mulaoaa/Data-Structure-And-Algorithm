#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int value;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode *tree_node_create(int value)
{
    TreeNode *node = malloc(sizeof *node);
    if (node != NULL) *node = (TreeNode){value, NULL, NULL};
    return node;
}

void preorder(const TreeNode *root)
{
    if (root == NULL) return;
    printf("%d ", root->value); /* 根 → 左 → 右 */
    preorder(root->left);
    preorder(root->right);
}

void inorder(const TreeNode *root)
{
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->value); /* 左 → 根 → 右 */
    inorder(root->right);
}

void postorder(const TreeNode *root)
{
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->value); /* 左 → 右 → 根 */
}

void tree_destroy(TreeNode *root)
{
    if (root == NULL) return;
    /* 必须先释放子树，最后释放仍保存子树地址的根节点。 */
    tree_destroy(root->left);
    tree_destroy(root->right);
    free(root);
}

int main(void)
{
    TreeNode *root = tree_node_create(1);
    if (root == NULL) return EXIT_FAILURE;
    root->left = tree_node_create(2);
    root->right = tree_node_create(3);
    if (root->left == NULL || root->right == NULL) {
        tree_destroy(root);
        return EXIT_FAILURE;
    }
    preorder(root); putchar('\n');
    inorder(root); putchar('\n');
    postorder(root); putchar('\n');
    tree_destroy(root);
    return EXIT_SUCCESS;
}
