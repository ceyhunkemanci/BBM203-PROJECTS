#include "RedBlackTree.h"

RedBlackTree::RedBlackTree()
    : root(nullptr)
{
}

RedBlackTree::~RedBlackTree()
{
    clear();
}

void RedBlackTree::clear()
{
    clear(root);
    root = nullptr;
}

void RedBlackTree::clear(ResearcherNode *node)
{
    //TODO:
    if (!node) return;
    clear(node->left);
    clear(node->right);
    delete node;
}

static Color getColor(ResearcherNode* n) {
    return n ? n->color : BLACK;
}

static void setColor(ResearcherNode* n, Color c) {
    if (n) n->color = c;
}

ResearcherNode *RedBlackTree::findResearcher(const std::string &fullName) const
{
    return find(root, fullName);
}

ResearcherNode *RedBlackTree::find(ResearcherNode *node, const std::string &fullName) const
{

//TODO: search and find researcher by name
    if (!node) return nullptr;

    if (fullName < node->data.fullName) return find(node->left, fullName);
    if (fullName > node->data.fullName) return find(node->right, fullName);
    return node;
}

bool RedBlackTree::insertResearcher(const Researcher &researcher)
{
    //attempt to insert, erturn true if success, false otherwise
    bool insertResearched = false;
    auto *node = new ResearcherNode(researcher);
    if (node->data.capacity > 0) {
        int *fresh = new int[node->data.capacity];
        for (int i = 0; i < node->data.numAssigned; i++) {
            fresh[i] = node->data.assignedArtifacts[i];
        }
        node->data.assignedArtifacts = fresh;
    }
    root = bstInsert(root, node, insertResearched);
    if (!insertResearched) {
        delete node;
        return false;
    }

    insertFixup(node);
    if (root) root->color = BLACK;
    return true;
}

ResearcherNode *RedBlackTree::bstInsert(ResearcherNode *current, ResearcherNode *node, bool &inserted)
{
    // TODO:
    // 1) Standard BST insert by node->data.fullName.
    // 2) If tree is empty, node becomes root (set inserted = true).
    // 3) If name already exists, inserted = false and return current without inserting.
    // 4) Otherwise insert and set inserted = true.
    // 5) Do not modify colors here (node->color already RED).
    ResearcherNode *parent = nullptr;
    ResearcherNode *curr = current;

    while (curr) {
        parent = curr;
        if (node->data.fullName < curr->data.fullName) {
            curr = curr->left;
        } else if (node->data.fullName > curr->data.fullName) {
            curr = curr->right;
        } else {
            inserted = false;
            return current;
        }
    }

    node->parent = parent;

    if (!parent) {
        current = node;
    } else if (node->data.fullName < parent->data.fullName) {
        parent->left = node;
    } else {
        parent->right = node;
    }

    inserted = true;
    return current;

}

void RedBlackTree::insertFixup(ResearcherNode *node)
{
    // TODO: Standard Red-Black insertion fixup.
    // While parent is RED, handle cases based on uncle's color and position.
    // Ensure root becomes BLACK at the end.
    while (node && node->parent && node->parent->color == RED) {
        ResearcherNode *parent = node->parent;
        ResearcherNode *grand = parent->parent;

        if (!grand) break;

        if (parent == grand->left) {
            ResearcherNode *uncle = grand->right;

            if (getColor(uncle) == RED) {
                setColor(parent, BLACK);
                setColor(uncle, BLACK);
                setColor(grand, RED);
                node = grand;
            } else {
                if (node == parent->right) {
                    node = parent;
                    rotateLeft(node);
                    parent = node->parent;
                    grand = parent ? parent->parent : nullptr;
                }
                setColor(parent, BLACK);
                setColor(grand, RED);
                if (grand) rotateRight(grand);
            }
        } else {

            ResearcherNode *uncle = grand->left;

            if (getColor(uncle) == RED) {
                setColor(parent, BLACK);
                setColor(uncle, BLACK);
                setColor(grand, RED);
                node = grand;
            } else {
                if (node == parent->left) {
                    node = parent;
                    rotateRight(node);
                    parent = node->parent;
                    grand = parent ? parent->parent : nullptr;
                }
                setColor(parent, BLACK);
                setColor(grand, RED);
                if (grand) rotateLeft(grand);
            }
        }
    }

    if (root) root->color = BLACK;
}

bool RedBlackTree::removeResearcher(const std::string &fullName)
{
    // TODO:
    // 1) Find node z with data.fullName == fullName.
    // 2) If not found, return false.
    // 3) Perform standard RBT delete:
    //    - Track original color of removed node.
    //    - If a black node is removed, call deleteFixup on the appropriate child.
    // 4) Free node memory.
    // 5) Return true.
    ResearcherNode *z = findResearcher(fullName);
    if (!z) return false;

    auto transplant = [&](ResearcherNode *u, ResearcherNode *v) {
        if (!u->parent) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v) v->parent = u->parent;
    };

    ResearcherNode *y = z;
    Color yOriginal = y->color;

    ResearcherNode *x = nullptr;
    ResearcherNode *xParent = nullptr;

    if (!z->left) {
        x = z->right;
        xParent = z->parent;
        transplant(z, z->right);
    } else if (!z->right) {
        x = z->left;
        xParent = z->parent;
        transplant(z, z->left);
    } else {
        y = minimum(z->right);
        yOriginal = y->color;
        x = y->right;

        if (y->parent == z) {
            xParent = y;
            if (x) x->parent = y;
        } else {
            xParent = y->parent;
            transplant(y, y->right);
            y->right = z->right;
            if (y->right) y->right->parent = y;
        }

        transplant(z, y);
        y->left = z->left;
        if (y->left) y->left->parent = y;
        y->color = z->color;
    }

    delete z;

    if (yOriginal == BLACK) {
        deleteFixup(x, xParent);
    }

    if (root) root->color = BLACK;
    return true;
}

void RedBlackTree::deleteFixup(ResearcherNode *node, ResearcherNode *parent)
{
    // TODO: Standard Red-Black deletion fixup.
    while ((node != root) && getColor(node) == BLACK) {

        bool isLeftChild = false;
        if (parent != nullptr && node == parent->left) isLeftChild = true;
        if (parent == nullptr && node == nullptr) isLeftChild = true; // aynı davranış için

        if (isLeftChild) {
            ResearcherNode *a = nullptr;
            if (parent != nullptr) a = parent->right;

            if (getColor(a) == RED) {
                setColor(a, BLACK);
                setColor(parent, RED);
                rotateLeft(parent);

                a = nullptr;
                if (parent != nullptr) a = parent->right;
            }

            ResearcherNode *aLeft = nullptr;
            ResearcherNode *aRight = nullptr;
            if (a != nullptr) {
                aLeft = a->left;
                aRight = a->right;
            }

            if (getColor(aLeft) == BLACK && getColor(aRight) == BLACK) {
                setColor(a, RED);
                node = parent;

                parent = nullptr;
                if (node != nullptr) parent = node->parent;
            } else {

                ResearcherNode *aRight2 = nullptr;
                if (a != nullptr) aRight2 = a->right;

                if (getColor(aRight2) == BLACK) {
                    ResearcherNode *aLeft2 = nullptr;
                    if (a != nullptr) aLeft2 = a->left;

                    setColor(aLeft2, BLACK);
                    setColor(a, RED);
                    if (a != nullptr) rotateRight(a);

                    a = nullptr;
                    if (parent != nullptr) a = parent->right;
                }

                setColor(a, getColor(parent));
                setColor(parent, BLACK);

                ResearcherNode *aRight3 = nullptr;
                if (a != nullptr) aRight3 = a->right;
                setColor(aRight3, BLACK);

                if (parent != nullptr) rotateLeft(parent);

                node = root;
                parent = nullptr;
            }
        } else {

            ResearcherNode *a = nullptr;
            if (parent != nullptr) a = parent->left;

            if (getColor(a) == RED) {
                setColor(a, BLACK);
                setColor(parent, RED);
                rotateRight(parent);

                a = nullptr;
                if (parent != nullptr) a = parent->left;
            }

            ResearcherNode *aRight = nullptr;
            ResearcherNode *aLeft = nullptr;
            if (a != nullptr) {
                aRight = a->right;
                aLeft = a->left;
            }

            if (getColor(aRight) == BLACK && getColor(aLeft) == BLACK) {
                setColor(a, RED);
                node = parent;

                parent = nullptr;
                if (node != nullptr) parent = node->parent;
            } else {

                ResearcherNode *aLeft2 = nullptr;
                if (a != nullptr) aLeft2 = a->left;

                if (getColor(aLeft2) == BLACK) {
                    ResearcherNode *aRight2 = nullptr;
                    if (a != nullptr) aRight2 = a->right;

                    setColor(aRight2, BLACK);
                    setColor(a, RED);
                    if (a != nullptr) rotateLeft(a);

                    a = nullptr;
                    if (parent != nullptr) a = parent->left;
                }

                setColor(a, getColor(parent));
                setColor(parent, BLACK);

                ResearcherNode *aLeft3 = nullptr;
                if (a != nullptr) aLeft3 = a->left;
                setColor(aLeft3, BLACK);

                if (parent != nullptr) rotateRight(parent);

                node = root;
                parent = nullptr;
            }
        }
    }

    setColor(node, BLACK);
}



ResearcherNode *RedBlackTree::minimum(ResearcherNode *node) const
{
    // TODO: Return leftmost node in subtree.
    ResearcherNode *current = node;
    while (current && current->left) current = current->left;
    return current;
}

void RedBlackTree::rotateLeft(ResearcherNode *x)
{
    // TODO: Standard left rotation.
    if (!x) return;
    ResearcherNode *y = x->right;
    if (!y) return;

    x->right = y->left;
    if (y->left) y->left->parent = x;

    y->parent = x->parent;

    if (!x->parent) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }

    y->left = x;
    x->parent = y;
}

void RedBlackTree::rotateRight(ResearcherNode *y)
{
    // TODO: Standard right rotation.
    if (!y) return;
    ResearcherNode *x = y->left;
    if (!x) return;

    y->left = x->right;
    if (x->right) x->right->parent = y;

    x->parent = y->parent;

    if (!y->parent) {
        root = x;
    } else if (y == y->parent->left) {
        y->parent->left = x;
    } else {
        y->parent->right = x;
    }

    x->right = y;
    y->parent = x;
}

int RedBlackTree::getResearcherCount() const
{
    return getResearcherCount(root);
}

int RedBlackTree::getResearcherCount(ResearcherNode *node) const
{
    // TODO: return size of subtree.
    if (!node) return 0;
    return 1 + getResearcherCount(node->left) + getResearcherCount(node->right);
}

int RedBlackTree::getTotalLoad() const
{
    return getTotalLoad(root);
}

int RedBlackTree::getTotalLoad(ResearcherNode *node) const
{
    // TODO: sum of data.numAssigned in subtree.
    if (!node) return 0;
    return getTotalLoad(node) + getTotalLoad(node->left) + getTotalLoad(node->right);
}

void RedBlackTree::traversePreOrderForStats() const
{
    traversePreOrderForStats(root);
}

void RedBlackTree::traversePreOrderForStats(ResearcherNode *node) const
{
    // TODO:
    // Pre-order traversal (node, left, right).
    // Students will decide what exactly to print in PRINT_STATS.
    if (!node) return;

    std::cout << node->data.fullName << " "
              << node->data.numAssigned << "/"
              << node->data.capacity << "\n";

    traversePreOrderForStats(node->left);
    traversePreOrderForStats(node->right);
}
