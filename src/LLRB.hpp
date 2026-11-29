#pragma once
#include <memory>
#include <utility>

// LLRB (2-3 tree) wirh unique, immutable keys gives all updates O(log n)
template <typename Key, typename Value>
class LLRB 
{
    struct Node {
        Key key;
        Value value;
        bool red=true;
        std::unique_ptr<Node> left, right;
        Node(const Key& k, const Value& v) : key(k), value(v) {}
    };


    using Link=std::unique_ptr<Node>;
    Link root;
    


    static bool isRed(const Link& n) { return n && n->red; }


    // Rotate  a right leaning ( red link) left
    // Input: subtree root h whose right child is red. returns new subtree root
    static Link rotateLeft(Link h) 
    {
        auto x=std::move(h->right);
        h->right= std::move(x->left);
        x->red=h->red;
        h->red=true;
        x->left=std::move(h);
        return x;
    }

    // Rotate  a left leaning ( red link) right
    // Input: subtree root h whose right child is red. returns new subtree root
    static Link rotateRight(Link h) 
    {
        auto x=std::move(h->left);
        h->left= std::move(x->right);
        x->red=h->red;
        h->red=true;
        x->right=std::move(h);
        return x;
    }

    
    // flips h and childrens color (to restore 2-3 invariant)
    static void flipColors(Node& h) 
    {
        h.red=!h.red;
        h.left->red=!h.left->red;
        h.right->red=!h.right->red;
    }



    // restores LLRB post-deletion
    static Link balance(Link h) {
        if (isRed(h->right)) 
        { 
            h=rotateLeft(std::move(h));
        }
        if (isRed(h->left) && isRed(h->left->left)) 
        {
            h=rotateRight(std::move(h));
        }
        if (isRed(h->left) && isRed(h->right)) 
        { 
            flipColors(*h);
        }
        
        return h;
    
    }


//insert to subtree at root h
    static Link insert(Link h, const Key& key, const Value& value) 
    {
        if (!h) 
            {return std::make_unique<Node>(key, value);}

            
        if (key < h->key)
        {
            h->left=insert(std::move(h->left), key, value);
        }else 
        if (h->key < key) 
        { 
            h->right=insert(std::move(h->right), key, value);
        }else 
        {
            h->value=value;
        }

        // must rebalance on the way back up
        if (isRed(h->right) && !isRed(h->left)) 
        {
            h=rotateLeft(std::move(h));
        }
        if (isRed(h->left) && isRed(h->left->left)) 
        {
            h=rotateRight(std::move(h));
        }
        if (isRed(h->left) && isRed(h->right)) 
        {
            flipColors(*h);
        }

        return h;

    }


    
    static Link moveRedLeft(Link h) 
    {
        flipColors(*h);

        if (isRed(h->right->left)) 
        {
            h->right= rotateRight(std::move(h->right));
            h       = rotateLeft(std::move(h)); 
            
            flipColors(*h);
        }
        return h;

    }

    static Link moveRedRight(Link h)
    {
        flipColors(*h);

        if (isRed(h->left->left)) 
        {
            h       = rotateRight(std::move(h )); 

            flipColors(*h);
        }

        return h;

    }



    // Returns the leftmost (global min) node of  subtree
    static const Node* minimum(const Node* h) 
    {
        while (h->left) 
        {
            h=h->left.get();
        }
        return h;
    }

    // deletes the smallest key and outputs new tree root
    static Link eraseMin(Link h) 
    {
        if (!h->left) 
            { return nullptr; }

            
        if (!isRed(h->left) && !isRed(h->left->left)) 
        {
            h= moveRedLeft(std::move(h));
        }
        
        h->left  = eraseMin(std::move(h->left));

        return balance(std::move(h));

    }


    
   //remove key from subtree with root h
    static Link erase(Link h, const Key& key) 
    {
        if (key < h->key) 
        {
            if (!isRed(h->left) && !isRed(h->left->left)) 
                { h=moveRedLeft(std::move(h)); }
            h->left=erase(std::move(h->left), key);

        } else // key is at h> (right subtree))
        {
            if (isRed(h->left)) 
            {
                h=rotateRight(std::move(h));
            }


            if (!(h->key <key)&& !(key <h->key) && !h->right) 
                { return nullptr; }

            if (!isRed(h->right) && !isRed(h->right->left))
            {
                h=moveRedRight(std::move(h));
            } 

            if (!(h->key <key)&& !(key <h->key)) 
            {
                const Node* successor =minimum(h->right.get());

                h->key=successor->key;
                h->value=successor->value;
                h->right=eraseMin(std::move(h->right));

            } else
            {
                h->right=erase(std::move(h->right), key);
            }
        }
        return balance(std::move(h));
    }



    template <typename Visitor>
    static void traverse(const Node* h,Visitor& visit) 
    {
        if (!h) 
            { return; }

        traverse(h->left.get(), visit);
        visit(h->key, h->value);
        traverse(h->right.get(), visit);
    }


    
public:
    // Returns true if the tree holds no keys
    bool empty() const { return !root; }


    // Looks up key returns pointer to its value or nullptr
    const Value* find(const Key& key) const 
    {
        const Node* h=root.get();
        while (h) 
        {
            if (key < h->key) 
            { 
                h=h->left.get();
            } else 
            if (h->key < key) 
            { 
                h=h->right.get();
            }
            else { return &h->value;}
                
        }
        return nullptr;
    }





    // O(log n) to insert key/replace if exists alreadty
    void insert(const Key& key, const Value& value) 
    {
        root= insert(std::move(root), key, value);
        root->red= false;
    }




    // O(log n) deletion of key (returns true if success, false if !found)
    bool erase(const Key& key) 
    {
        if (!find(key)) 
            { return false;}

            
        if ( !isRed(root->left) &&  !isRed(root->right)) 
        {
            root->red =true; 
        }
        
        root =erase(std::move(root), key);
        if (root) 
        { root->red=false; }
        
        return true;
    }




    // o(log n) to remove and return the minimum (highest prio) key
    Value popMin() 
    {
        Value value=minimum(root.get())->value;

        if (!isRed(root->left) && !isRed(root->right)) 
        { 
            root->red=true;
        }

        root=eraseMin(std::move(root));
        if (root) 
        {
            root->red=false;
        }
        return value;
        
    }

    
    
    template <typename Visitor>
    void forEach(Visitor visit) const { traverse(root.get(), visit); }

};
