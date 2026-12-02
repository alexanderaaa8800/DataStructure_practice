#include <iostream>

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


int main()
{
    MinHeap<int> A(20);
    int arr_int[6] = {3,6,4,9,10,33};
    A.MakeHeapFromArr(arr_int,6);
    A.print_preOrder(0);

}