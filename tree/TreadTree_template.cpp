#include <iostream>
enum class PointerTag
{
    link = 0,
    thread = 1
};

template <class T>
struct ThreadBinNode
{
    T data;
    ThreadBinNode* lchild;
    ThreadBinNode* rchild;
    PointerTag ltag;
    PointerTag rtag;

    ThreadBinNode(int val):
        data(val) , lchild(nullptr) , rchild(nullptr) , ltag(PointerTag::link) , rtag(PointerTag::link){}
};



#include <iostream>

template <class T>
class ThreadedBinTree
{
    private:
    T RefValue;
    ThreadBinNode<T>* root;

    void InOrderThreading(ThreadBinNode<T>* current , ThreadBinNode<T>*& pre );
    void PreOrderThreading(ThreadBinNode<T>* current , ThreadBinNode<T>*& pre );
    void PostOrderThreading(ThreadBinNode<T>* current , ThreadBinNode<T>*& pre );
    public:

    ThreadBinNode<T>*& Root(){return root;}
    ThreadedBinTree():root(nullptr){}
    ThreadedBinTree(T v):RefValue(v),root(nullptr){}
    ~ThreadedBinTree(){destory(root);}
    bool isEmpty(){return root == nullptr;}
    bool isFull(){return true;}
    void destory(ThreadBinNode<T> *& current);
    ThreadBinNode<T>* Parent(ThreadBinNode<T>* start,ThreadBinNode<T>* current);
    void PreOrder(ThreadBinNode<T>* p);
    void InOrder(ThreadBinNode<T>* p);
    void PostOrder(ThreadBinNode<T>* p);
    void CreateInOrderThread();
    void CreatePreOrderThread();
    void CreatePostOrderThread();
    void CreateBinTree(ThreadBinNode<T>* &p);
    int Countleaf(ThreadBinNode<T> *p);
    int Depth(ThreadBinNode<T>* p);
    void InOrderTraverseThreaded();
    void PreOrderTraverseThreaded();
    void PostOrderTraverseThreaded();

};

template <class T>
void ThreadedBinTree<T>::destory(ThreadBinNode<T> *& current)
{
    if(current != nullptr)
    {
        if(current->ltag == PointerTag::link)
        {
            destory(current->lchild);
        }
        if(current->rtag == PointerTag::link)
        {
            destory(current->rchild);
        }
        delete current;
    }
}

template <class T>
ThreadBinNode<T>* ThreadedBinTree<T>::Parent(ThreadBinNode<T>* start,ThreadBinNode<T>* current)
{
    if(start == nullptr || current == nullptr || start ==nullptr)
        {return nullptr;}

    if( (start->ltag == PointerTag::link && start->lchild == current) ||
        (start->rtag == PointerTag::link && start->rchild == current) )
        {return start;}
    if (start->ltag == PointerTag::link)
    {
        ThreadBinNode<T>* parent = Parent(start->lchild,current);
        if (parent != nullptr)
        {
            return parent;
        }
    }

    if (start->rtag ==PointerTag::link)
    {
        return Parent(start->rchild,current);
    }

    return nullptr;
}

template <class T>
void ThreadedBinTree<T>::PreOrder(ThreadBinNode<T>* p)
{
    if(p)
    {
        std::cout<<p->data<<std::endl;
        if(p->ltag == PointerTag::link)
            {PreOrder(p->lchild);}
        if(p->rtag == PointerTag::link)
            {PreOrder(p->rchild);}
    }
}

template <class T>
void ThreadedBinTree<T>::InOrder(ThreadBinNode<T>* p)
{
    if(p)
    {
        if(p->ltag == PointerTag::link)
            {InOrder(p->lchild);}
        std::cout<<p->data<<std::endl;
        if(p->rtag == PointerTag::link)
            {InOrder(p->rchild);}
    }
}

template <class T>
void ThreadedBinTree<T>::PostOrder(ThreadBinNode<T>* p)
{
    if(p)
    {
        if(p->ltag == PointerTag::link)
            {PostOrder(p->lchild);}
        if(p->rtag == PointerTag::link)
            {PostOrder(p->rchild);}
        std::cout<<p->data<<std::endl;
    }
}

template <class T>
void ThreadedBinTree<T>::CreateInOrderThread()
{
    ThreadBinNode<T>* pre = nullptr;
    InOrderThreading(this->root,pre);

    if(pre != nullptr)
    {
        pre->rtag = PointerTag::thread;
    }
}

template <class T>
void ThreadedBinTree<T>::CreatePreOrderThread()
{
    ThreadBinNode<T>* pre =nullptr;
    PreOrderThreading(this->root,pre);

    if(pre != nullptr)
    {
        pre->rtag = PointerTag::thread;
    }
}

template <class T>
void ThreadedBinTree<T>::CreatePostOrderThread()
{
    ThreadBinNode<T>* pre =nullptr;
    PostOrderThreading(this->root,pre);

    if(pre != nullptr && pre->rchild == nullptr)
    {
        pre->rtag = PointerTag::thread;
    }
}



template <class T>
void ThreadedBinTree<T>::CreateBinTree(ThreadBinNode<T>* &p)
{
    T x;
    std::cin>>x;
    if(x != RefValue)
    {
        p = new ThreadBinNode<T>(x);
        CreateBinTree(p->lchild);
        CreateBinTree(p->rchild);
    }
}

template <class T>
int ThreadedBinTree<T>::Countleaf(ThreadBinNode<T> *p)
{
    if(!p)
    {return 0;}
    else
    {
        if(!p->lchild && !p->rchild)
        return 1;
    }
    return Countleaf(p->lchild)+Countleaf(p->rchild);
}

template <class T>
int ThreadedBinTree<T>::Depth(ThreadBinNode<T>* p)
{
    int depthval,depthLeft,depthRight;
    if(!p)
    {depthval = 0;}
    else
    {
        depthLeft = Depth(p->lchild);
        depthRight = Depth(p->rchild);
        depthval = 1+(depthLeft > depthRight ? depthLeft:depthRight);
    }
    return depthval;
}

template <class T>
void ThreadedBinTree<T>::InOrderThreading(ThreadBinNode<T>* current , ThreadBinNode<T>*& pre)
{
    if(current == nullptr){return;}
    InOrderThreading(current->lchild,pre);
    if(current->lchild == nullptr)
    {
        current->ltag = PointerTag::thread;
        current->lchild = pre;
    }
    if(pre!=nullptr && pre->rchild == nullptr)
    {
        pre->rtag = PointerTag::thread;
        pre->rchild = current;
    }
    pre = current;
    InOrderThreading(current->rchild,pre);

}

template <class T>
void ThreadedBinTree<T>::PreOrderThreading(ThreadBinNode<T>* current , ThreadBinNode<T>*& pre )
{
    if(current == nullptr){return;}

    if(current->lchild == nullptr)
    {
        current->ltag = PointerTag::thread;
        current->lchild = pre;
    }
    if(pre!=nullptr && pre->rchild == nullptr)
    {   
        pre->rtag = PointerTag::thread;
        pre->rchild = current;
    }
    pre = current;
    if(current->ltag == PointerTag::link)
    {
        PreOrderThreading(current->lchild,pre);
    }
    if(current->rtag == PointerTag::link)
    {
        PreOrderThreading(current->rchild,pre);
    }
    
}

template <class T>
void ThreadedBinTree<T>::PostOrderThreading(ThreadBinNode<T>* current , ThreadBinNode<T>*& pre )
{
    if(current == nullptr){return;}
    if(current->ltag == PointerTag::link)
    {
        PostOrderThreading(current->lchild,pre);
    }
    if(current->rtag == PointerTag::link)
    {
        PostOrderThreading(current->rchild,pre);
    }
    
    if(current->lchild == nullptr)
    {
        current->ltag = PointerTag::thread;
        current->lchild = pre;
    }
    if(pre!=nullptr && pre->rchild == nullptr)
    {
        pre->rtag = PointerTag::thread;
        pre->rchild = current;
    }
    pre = current;
}

template <class T>
void ThreadedBinTree<T>::InOrderTraverseThreaded()
{
    if(this->root == nullptr){return;}
    ThreadBinNode<T>* cur = this->root;
    while(cur->lchild != nullptr && cur->ltag == PointerTag::link)
    {
        cur = cur->lchild;
    }


    while(cur != nullptr)
    {   
        std::cout<<cur->data<<std::endl;
        if(cur->rtag == PointerTag::link)
        {
            cur = cur->rchild;
            while(cur->lchild != nullptr && cur->ltag == PointerTag::link)
            {
                cur = cur->lchild;
            }
        }
        else if(cur->rtag == PointerTag::thread)
        {
            cur = cur->rchild;
        }


    }
}

template <class T>
void ThreadedBinTree<T>::PreOrderTraverseThreaded()
{
    if(this->root == nullptr){return;}
    ThreadBinNode<T>* cur = this->root;
    while(cur != nullptr)
    {
        std::cout<<cur->data<<std::endl;
        if(cur->rtag == PointerTag::thread)
        {
            cur = cur->rchild;
        }
        else if(cur->rtag == PointerTag::link)
        {
            if(cur->ltag == PointerTag::link)
            {
                cur = cur->lchild;
            } 
            else if(cur->ltag == PointerTag::thread)
            {
                cur = cur->rchild;
            }
        }

    }
}

template <class T>
void ThreadedBinTree<T>::PostOrderTraverseThreaded()
{
    if(this->root == nullptr){return;}
    ThreadBinNode<T>* cur = this->root;

    while(cur->lchild != nullptr && cur->ltag == PointerTag::link)
    {
        cur = cur->lchild;
    }
    bool flag = false;
    while(cur != nullptr)
    {   
        if(flag == true)
        {
            cur = Parent(root,cur);    
            
        }

        std::cout<<cur->data<<std::endl;
        if(cur->rtag == PointerTag::link)
        {
            cur = cur->rchild;
            while(cur->lchild != nullptr && cur->ltag == PointerTag::link)
            {
                cur = cur->lchild;
            }
            flag = true;

        }
        else if(cur->rtag == PointerTag::thread)
        {
            cur = cur->rchild;
        }


    }

}



int main()
{
    ThreadedBinTree<int> A(-1);
    A.CreateBinTree(A.Root());
    A.CreatePostOrderThread();

    A.PostOrderTraverseThreaded();
}