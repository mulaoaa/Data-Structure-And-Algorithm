#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

typedef struct TreeNode {
    int value;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

/* 题 1：二叉树最大深度。空树深度为 0。 */
size_t maximum_depth(const TreeNode *root)
{
    if (root == NULL) return 0;
    size_t left = maximum_depth(root->left);
    size_t right = maximum_depth(root->right);
    return 1 + (left > right ? left : right);
}

/* 题 2：判断二叉树是否镜像对称。 */
static bool mirror(const TreeNode *left, const TreeNode *right)
{
    if (left == NULL || right == NULL) return left == right;
    return left->value == right->value
        && mirror(left->left, right->right)
        && mirror(left->right, right->left);
}

bool is_symmetric(const TreeNode *root)
{
    return root == NULL || mirror(root->left, root->right);
}

/*
 * 返回当前子树中找到的目标数量，并通过 answer 保存最近公共祖先。
 * 与常见简化版本相比，这一实现会验证 a、b 确实都存在于树中。
 */
static size_t lca_search(const TreeNode *root, const TreeNode *a,
                         const TreeNode *b, const TreeNode **answer)
{
    if (root == NULL) {
        return 0;
    }

    size_t found = lca_search(root->left, a, b, answer)
                 + lca_search(root->right, a, b, answer);
    if (root == a) {
        ++found;
    }
    if (root == b && b != a) {
        ++found;
    }
    if (found >= 2 && *answer == NULL) {
        *answer = root;
    }
    return found > 2 ? 2 : found;
}

/* 题 3：求两个确实存在的节点的最近公共祖先；缺失时返回 NULL。 */
const TreeNode *lowest_common_ancestor(const TreeNode *root,
                                       const TreeNode *a,
                                       const TreeNode *b)
{
    if (a == NULL || b == NULL) {
        return NULL;
    }
    if (a == b) {
        /* 相同目标只需验证该节点存在。 */
        if (root == NULL) {
            return NULL;
        }
        if (root == a) {
            return root;
        }
        const TreeNode *left = lowest_common_ancestor(root->left, a, b);
        return left != NULL ? left
                            : lowest_common_ancestor(root->right, a, b);
    }

    const TreeNode *answer = NULL;
    return lca_search(root, a, b, &answer) == 2 ? answer : NULL;
}

int main(void)
{
    /*
     * 左右两侧必须使用不同节点。树中共享同一个子节点会形成 DAG，
     * 破坏“每个非根节点只有一个父节点”的树结构定义。
     */
    TreeNode n4 = {4, NULL, NULL}, n5 = {5, NULL, NULL};
    TreeNode mirror5 = {5, NULL, NULL}, mirror4 = {4, NULL, NULL};
    TreeNode n2 = {2, &n4, &n5}, n3 = {2, &mirror5, &mirror4};
    TreeNode root = {1, &n2, &n3};
    printf("最大深度：%zu\n", maximum_depth(&root));
    printf("对称：%s\n", is_symmetric(&root) ? "是" : "否");
    printf("4 与 5 的公共祖先：%d\n",
           lowest_common_ancestor(&root, &n4, &n5)->value);
    return 0;
}
