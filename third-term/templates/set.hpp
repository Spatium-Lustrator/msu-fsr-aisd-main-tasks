#include <cstddef>
#include <iterator>

template <class DataType>
class BinarySearchTree;

template <class DataType>
class CustomIterator;

template <class DataType>
class BinarySearchTreeNode {

private:

    DataType value;

    BinarySearchTreeNode<DataType>* parent;
    BinarySearchTreeNode<DataType>* left;
    BinarySearchTreeNode<DataType>* right;

public:

    BinarySearchTreeNode(DataType v, BinarySearchTreeNode<DataType>* p) {

        value = v;

        parent = p;
        left = nullptr;
        right = nullptr;

    }

    BinarySearchTreeNode<DataType>* find_inorder_succsessor() {

        BinarySearchTreeNode<DataType>* current = this->right;

        while (current != nullptr && current->left != nullptr) current = current->left;

        return current;

    }


    BinarySearchTreeNode<DataType>* find_inorder_succsessor_mirrored() {

        BinarySearchTreeNode<DataType>* current = this->left;

        while (current != nullptr && current->right != nullptr) current = current->right;

        return current;

    }

    void add_child(DataType value_child) {

        if (value_child < value) {

            if (left == nullptr) left = new BinarySearchTreeNode(value_child, this);
            left->add_child(value_child);

        }

        if (value_child > value) {

            if (right == nullptr) right = new BinarySearchTreeNode(value_child, this);
            right->add_child(value_child);

        }
    }

    DataType get_value() {return value;};

    friend class BinarySearchTree<DataType>;
    friend class CustomIterator<DataType>;

};

template <class DataType>
class BinarySearchTree {

protected:

    BinarySearchTreeNode<DataType>* root;

    BinarySearchTreeNode<DataType>* traverse_to_value(DataType value) {

        BinarySearchTreeNode<DataType>* current = root;
        BinarySearchTreeNode<DataType>* result = nullptr;

        while (current != nullptr && value != current->value) {

            result = current;

            if (value < current->value) {

                current = current->left;

            } else if (value > current->value) {

                current = current->right;

            }

        }

        if (current != nullptr && current->value == value) return current;

        return result;

    }

    void swap(BinarySearchTreeNode<DataType>* node_first, BinarySearchTreeNode<DataType>* node_second) {

        BinarySearchTreeNode<DataType>* parent = node_first->parent;

        if (parent == nullptr) {

            root = node_second;

        } else if (parent->left == node_first) {

            parent->left = node_second;

        } else if (parent->right == node_first) {

            parent->right = node_second;

        }

        if (node_second != nullptr) node_second->parent = parent;

    }

    void actually_delete_node(BinarySearchTreeNode<DataType>* node_to_delete) {

        BinarySearchTreeNode<DataType>* tmp;

        if (node_to_delete->left == nullptr) {

            swap(node_to_delete, node_to_delete->right);

        } else if (node_to_delete->right == nullptr) {

            swap(node_to_delete, node_to_delete->left);

        } else {

            tmp = node_to_delete->find_inorder_succsessor();
            
            node_to_delete->value = tmp->value;
            actually_delete_node(tmp);

        }

    }

public:

    BinarySearchTree() {

        root = nullptr;

    }

    void insert_node(DataType value_to_insert) {

        if (root == nullptr) { root = new BinarySearchTreeNode<DataType>(value_to_insert, nullptr); } else { root->add_child(value_to_insert); }

    }

    void delete_node(BinarySearchTreeNode<DataType>* node_to_delete) {

        actually_delete_node(node_to_delete);

    }

    void delete_node(DataType value) {

        BinarySearchTreeNode<DataType>* node_to_delete = traverse_to_value(value);
        if (node_to_delete->value == value) actually_delete_node(node_to_delete);

    }

    CustomIterator<DataType> get_begin() {

        BinarySearchTreeNode<DataType>* tmp = this->root;

        while (tmp->left != nullptr) {tmp = tmp->left;}

        return CustomIterator<DataType>(tmp);

    };

    CustomIterator<DataType> get_end() {

        return CustomIterator<DataType>(nullptr);
    
    };
    
};

template <class DataType>
class CustomIterator {

private:

    BinarySearchTreeNode<DataType>* pointer_to_node;

public:

    typedef std::ptrdiff_t difference_type;
    typedef DataType value_type;
    typedef std::bidirectional_iterator_tag iterator_category;
    typedef const DataType* pointer ;
    typedef const DataType& reference;



    CustomIterator(BinarySearchTreeNode<DataType>* p) {pointer_to_node = p;}

    BinarySearchTreeNode<DataType>* get_pointer() {return pointer_to_node;};

    DataType& operator*() {return pointer_to_node->value;};
    DataType* operator->() {return &(pointer_to_node->value);};

    const CustomIterator& operator++() {

        if (pointer_to_node != nullptr) {

            if (pointer_to_node->right == nullptr) {

                while (pointer_to_node->parent != nullptr && pointer_to_node->parent->left != pointer_to_node) pointer_to_node = pointer_to_node->parent;

                pointer_to_node = pointer_to_node->parent;

            } else {

                pointer_to_node = pointer_to_node->find_inorder_succsessor();

            }

        }

        return *this;
    }

    const CustomIterator& operator--() {
        
        if (pointer_to_node != nullptr) {

            if (pointer_to_node->left == nullptr) {

                while (pointer_to_node->parent != nullptr && pointer_to_node->parent->right != pointer_to_node) pointer_to_node = pointer_to_node->parent;

                pointer_to_node = pointer_to_node->parent;

            } else {

                pointer_to_node = pointer_to_node->find_inorder_succsessor_mirrored();

            }

        }

        return *this;
    }

    friend bool operator!=(const CustomIterator& iterator_first, const CustomIterator& iterator_second) { return iterator_first.pointer_to_node != iterator_second.pointer_to_node; }

    friend bool operator==(const CustomIterator& iterator_first, const CustomIterator& iterator_second) { return iterator_first.pointer_to_node == iterator_second.pointer_to_node; }




};

template <class DataType>
class CustomSet: protected BinarySearchTree<DataType> {

private:

public:

    void insert(DataType value) { this->insert_node(value); };

    void erase(DataType value) { this->delete_node(value); };

    void erase(CustomIterator<DataType> iterator) { 
        delete_node(iterator.get_pointer());
    };

    bool count(DataType value) {

        BinarySearchTreeNode<DataType>* tmp = this->traverse_to_value(value);
        return tmp->get_value() == value;

    };

    CustomIterator<DataType> find(DataType value) {

        BinarySearchTreeNode<DataType>* tmp = this->traverse_to_value(value);
        return CustomIterator(tmp);

    };

    CustomIterator<DataType> begin() { return this->get_begin(); };

    CustomIterator<DataType> end() {  return this->get_end(); };

};

