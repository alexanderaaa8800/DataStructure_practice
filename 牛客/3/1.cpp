#include <iostream>

template <class T>
class SeqBinTree
{   
private:
    T RefValue;
    T* nodes;
    int capacity;
    int lastIndex;

public:
    SeqBinTree(const int& maxSize,const int& refrence):capacity(maxSize),RefValue(refrence),lastIndex(-1)
    {
        nodes = new T[capacity];
    }
    ~SeqBinTree()
    {delete[] nodes;}
    int leftChildIndex(int cur){if(2*cur +1 > lastIndex){return -1;}    return 2*cur + 1;}
    int rightChildIndex(int cur){if(2*cur +2 > lastIndex){return -1;}   return 2*cur + 2;}
    int parentIndex(int cur){if(cur == 0){return -1;}   return (cur - 1)/2;}
    void PreOrder(int cur);
    void InOrder(int cur);
    void PostOrder(int cur);
    T getData(int i)
    {   
        if(i>capacity || i<0){std::cout<<"SeqBinTree::getData:: Error;\n"; }
        return nodes[i];
    }
    void assignByArray(T* arr,int arr_size);
    void Print_BySeq();

};

template <class T>
void SeqBinTree<T>::PreOrder(int cur)
{
    if(cur == -1 ){return;}
    if(nodes[cur] == RefValue){return;}
    int l_Index = leftChildIndex(cur);
    int r_Index = rightChildIndex(cur);
    std::cout<<getData(cur)<<" ";
    PreOrder(l_Index);
    PreOrder(r_Index);
}

template <class T>
void SeqBinTree<T>::InOrder(int cur)
{
    if(cur == -1 ){return;}
    if(nodes[cur] == RefValue){return;}
    int l_Index = leftChildIndex(cur);
    int r_Index = rightChildIndex(cur);
    InOrder(l_Index);
    std::cout<<getData(cur)<<" ";
    InOrder(r_Index);

}

template <class T>
void SeqBinTree<T>::PostOrder(int cur)
{
    if(cur == -1 ){return;}
    if(nodes[cur] == RefValue){return;}
    int l_Index = leftChildIndex(cur);
    int r_Index = rightChildIndex(cur);
    PostOrder(l_Index);
    PostOrder(r_Index);
    std::cout<<getData(cur)<<" "; 
}
 
template <class T>
void SeqBinTree<T>::assignByArray(T* arr,int arr_size)
{
    for(int i = 0;i<arr_size;++i)
    {
        nodes[i] = arr[i];
    }
    lastIndex = arr_size -1;
}

template <class T>
void SeqBinTree<T>::Print_BySeq()
{
    for(int i =0;i <= lastIndex;++i)
    {
        std::cout<<nodes[i]<<" ";
    }
}


int main()
{
    int tmp;
    std::cin>>tmp;
    int* arr_tmp = new int[tmp];
    for(int i=0;i<tmp;++i)
    {
        std::cin>>arr_tmp[i];
    }
    SeqBinTree<int> A(2*tmp,0);
    A.assignByArray(arr_tmp,tmp); 
   A.PreOrder(0);std::cout<<std::endl;
   A.InOrder(0);std::cout<<std::endl;
   A.PostOrder(0);
   delete[] arr_tmp;
}