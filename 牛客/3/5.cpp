#include <iostream>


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

    public:
    BinTreeNode<T>* root;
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


template <class T>
class MinHeap//堆顶是0,空是-1
{
    private:
        T* heap;
        int currentSize;
        int maxHeapSize;

        void siftDown(const int& start);//大的下沉
        void siftUp(const int& start);//把小的上浮
        void Swap(const int& i,const int& j);
    public:
        T min(){if(isEmpty()){std::cout<<"Error,heap_empty";return heap[0];}   return heap[0];}
        MinHeap(int maxSize);
        ~MinHeap();
        bool Insert(const T& item);
        bool RemoveMin();

        bool isEmpty()const;
        bool isFull()const;
        void MakeEmpty();

        void print_preOrder(int cur);

        int findLchild(int cur)
        {
            if( cur > currentSize - 1 ){return 2*maxHeapSize; }
            return 2*cur + 1;
        }
        int findRchild(int cur)
        {
            if(cur > currentSize - 1 ){return 2*maxHeapSize; }
            return 2*cur + 2;
        }
        int findParent(int cur)
        {
            return (cur-1)/2;
        }

        bool MakeHeapFromArr(T* arr,int size);

};

template <class T>
void MinHeap<T>::Swap(const int& i,const int& j)
{
    T tmp = heap[i];
    heap[i] = heap[j];
    heap[j] = tmp;
}

template <class T>
MinHeap<T>::MinHeap(int maxSize):maxHeapSize(maxSize)
{
    heap = new T[maxSize];
    currentSize = 0;
}

template <class T>
MinHeap<T>::~MinHeap()
{
    delete[] heap;
}

template <class T>
void MinHeap<T>::siftDown(const int& start)
{
    T tmp = heap[start];
    int cur_pos = start;
    int next_pos = findLchild(start);
    while(next_pos <= currentSize-1)
    {
        if(next_pos + 1<= currentSize - 1 && heap[next_pos+1] < heap[next_pos]) {next_pos++;}

        if(tmp < heap[next_pos])
        {
            break;
        }

        heap[cur_pos] = heap[next_pos];
        cur_pos = next_pos;
        next_pos = findLchild(cur_pos);
    }

    heap[cur_pos] = tmp;

}

template <class T>
void MinHeap<T>::siftUp(const int& start)
{
    int cur_pos = start;
    while(cur_pos > 0)
    {
        if(heap[cur_pos] < heap[findParent(cur_pos)])
        {
            Swap(cur_pos,findParent(cur_pos));
            cur_pos = findParent(cur_pos);
        }
        else
        {
            break;
        }

    }

}

template <class T>
bool MinHeap<T>::isEmpty()const
{
    return currentSize == 0;
}

template <class T>
bool MinHeap<T>::isFull()const
{
    return currentSize == maxHeapSize;
}

template <class T>
bool MinHeap<T>::Insert(const T& item)
{
    if(isFull()){return false;}

    currentSize++;
    heap[currentSize-1] = item;
    siftUp(currentSize-1);

    return true;

}

template <class T>
bool MinHeap<T>::RemoveMin()
{
    if(isEmpty()){return false;}

    if(currentSize == 1){currentSize = 0; return true;}
    heap[0] = heap[currentSize-1];
    currentSize--;
    siftDown(0);

    return true;
}

template <class T>
void MinHeap<T>::MakeEmpty()
{
    currentSize = 0;
}

template <class T>
bool MinHeap<T>::MakeHeapFromArr(T* arr ,int size)
{
    if(size > maxHeapSize){return false;}

    MakeEmpty();

    for(int i = 0 ; i<size;++i)
    {
        Insert(arr[i]);
    }

    return true;
}

template <class T>
void MinHeap<T>::print_preOrder(int cur)
{
    if(cur >= currentSize){return;}
        std::cout<<heap[cur]<<std::endl;
        print_preOrder(findLchild(cur));
        print_preOrder(findRchild(cur));

}



