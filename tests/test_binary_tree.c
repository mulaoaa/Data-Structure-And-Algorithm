#include <assert.h>

#define main binary_tree_problems_demo_main
#include "../code/13_binary_tree_problems.c"
#undef main

int main(void)
{
    assert(maximum_depth(NULL) == 0);
    assert(is_symmetric(NULL));

    TreeNode left = {2, NULL, NULL};
    TreeNode right = {3, NULL, NULL};
    TreeNode root = {1, &left, &right};
    assert(maximum_depth(&root) == 2);
    assert(!is_symmetric(&root));
    assert(lowest_common_ancestor(&root, &left, &right) == &root);
    TreeNode absent = {99, NULL, NULL};
    assert(lowest_common_ancestor(&root, &left, &absent) == NULL);
    assert(lowest_common_ancestor(&root, &left, &left) == &left);
    return 0;
}
