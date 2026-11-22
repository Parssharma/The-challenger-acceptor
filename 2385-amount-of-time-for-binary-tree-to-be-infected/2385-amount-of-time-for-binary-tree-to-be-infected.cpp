
class Solution {
public:
    TreeNode* createParentMaping(
        TreeNode* root,
        int target,
        map<TreeNode*, TreeNode*>& nodeToParent
    ) {
        TreeNode* res = NULL;
        queue<TreeNode*> q;
        q.push(root);

        nodeToParent[root] = NULL;

        while (!q.empty()) {
            TreeNode* front = q.front();
            q.pop();

            if (front->val == target) {
                res = front;
            }

            if (front->left) {
                nodeToParent[front->left] = front;
                q.push(front->left);
            }

            if (front->right) {
                nodeToParent[front->right] = front;
                q.push(front->right);
            }
        }

        return res;
    }

    int burnTree(
        map<TreeNode*, TreeNode*>& nodeToParent,
        TreeNode* root
    ) {
        map<TreeNode*, bool> visited;
        queue<TreeNode*> q;

        q.push(root);
        visited[root] = true;

        int ans = 0;

        while (!q.empty()) {
            int size = q.size();
            bool flag = false;

            for (int i = 0; i < size; i++) {
                TreeNode* front = q.front();
                q.pop();

                if (front->left && !visited[front->left]) {
                    flag = true;
                    q.push(front->left);
                    visited[front->left] = true;
                }

                if (front->right && !visited[front->right]) {
                    flag = true;
                    q.push(front->right);
                    visited[front->right] = true;
                }

                if (nodeToParent[front] &&
                    !visited[nodeToParent[front]]) {
                    flag = true;
                    q.push(nodeToParent[front]);
                    visited[nodeToParent[front]] = true;
                }
            }

            if (flag) {
                ans++;
            }
        }

        return ans;
    }

    int amountOfTime(TreeNode* root, int start) {
        if (root == NULL) return 0;

        map<TreeNode*, TreeNode*> nodeToParent;

        TreeNode* targetNode =
            createParentMaping(root, start, nodeToParent);

        return burnTree(nodeToParent, targetNode);
    }
};
