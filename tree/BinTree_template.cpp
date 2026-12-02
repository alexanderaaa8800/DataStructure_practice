#include <iostream>
#include <queue>


template <class T>
struct BinTreeNode
{
    T data{};
    BinTreeNode<T>* leftChild = nullptr;
    BinTreeNode<T>* rightChild = nullptr;
    BinTreeNode(const T& d,BinTreeNode* l = nullptr,BinTreeNode* r = nullptr):data(d),leftChild(l),rightChild(r){}

};

template <class T>
class BinTree
{
    private:
    T RefValue;
    BinTreeNode<T>* root;
    public:

    BinTreeNode<T>*& Root(){return root;}
    BinTree():root(nullptr){}
    BinTree(T v):RefValue(v),root(nullptr){}
    ~BinTree(){destory(root);}
    bool isEmpty(){return root == nullptr;}
    bool isFull(){return true;}
    void destory(BinTreeNode<T> *& current);
    BinTreeNode<T>* Parent(BinTreeNode<T>* start,BinTreeNode<T>* current);
    void PreOrder(BinTreeNode<T>* p);
    void InOrder(BinTreeNode<T>* p);
    void PostOrder(BinTreeNode<T>* p);
    void LevelOrder();
    void CreateBinTree(BinTreeNode<T>* &p);
    int Countleaf(BinTreeNode<T> *p);
    int Depth(BinTreeNode<T>* p);

};

template <class T>
void BinTree<T>::destory(BinTreeNode<T> *& current)
{
    if(current != nullptr)
    {
        destory(current->leftChild);
        destory(current->rightChild);
        delete current;
    }
}

template <class T>
BinTreeNode<T>* BinTree<T>::Parent(BinTreeNode<T>* start,BinTreeNode<T>* current)
{
    if(start == nullptr){return nullptr;}
    if(start->leftChild == current||start->rightChild==current){return start;}
    BinTreeNode<T>* p = Parent(start->leftChild,current);
    if(p !=nullptr){return p;}
    else return Parent(start->rightChild,current);
}

template <class T>
void BinTree<T>::PreOrder(BinTreeNode<T>* p)
{
    if(p)
    {
        std::cout<<p->data<<" ";
        PreOrder(p->leftChild);
        PreOrder(p->rightChild);

    }
}

template <class T>
void BinTree<T>::InOrder(BinTreeNode<T>* p)
{
    if(p)
    {
        PreOrder(p->leftChild);
        std::cout<<p->data<<" ";
        PreOrder(p->rightChild);
    }
}

template <class T>
void BinTree<T>::PostOrder(BinTreeNode<T>* p)
{
    if(p)
    {
        PostOrder(p->leftChild);
        PostOrder(p->rightChild);
        std::cout<<p->data<<" ";
    }
}

template <class T>
void BinTree<T>::CreateBinTree(BinTreeNode<T>* &p)
{
    T x;
    std::cin>>x;
    if(x != RefValue)
    {
        p = new BinTreeNode<T>(x);
        CreateBinTree(p->leftChild);
        CreateBinTree(p->rightChild);
    }
}

template <class T>
int BinTree<T>::Countleaf(BinTreeNode<T> *p)
{
    if(!p)
    {return 0;}
    else
    {
        if(!p->leftChild && !p->rightChild)
        return 1;
    }
    return Countleaf(p->leftChild)+Countleaf(p->rightChild);
}

template <class T>
int BinTree<T>::Depth(BinTreeNode<T>* p)
{
    int depthval,depthLeft,depthRight;
    if(!p)
    {depthval = 0;}
    else
    {
        depthLeft = Depth(p->leftChild);
        depthRight = Depth(p->rightChild);
        depthval = 1+(depthLeft > depthRight ? depthLeft:depthRight);
    }
    return depthval;
}

template <class T>
void BinTree<T>::LevelOrder()
{
    if(root == nullptr){return;}
    std::queue<BinTreeNode<T>*> q;
    q.push(root);
    while(!q.empty())
    {
        std::cout<<q.front()->data;
        BinTreeNode<T>* tmp_lchild = q.front()->leftChild;
        BinTreeNode<T>* tmp_rchild = q.front()->rightChild;
        if(tmp_lchild != nullptr)
        {
            q.push(q.front()->leftChild);
        }
        if(tmp_rchild != nullptr)
        {
            q.push(q.front()->rightChild);
        }
        q.pop();

    }
}




int main()
{   int tmp;
    std::cin>>tmp;
    BinTree<int> A(0);
    A.CreateBinTree(A.Root());
    A.PreOrder(A.Root());
    A.InOrder(A.Root());
    A.PostOrder(A.Root());
}