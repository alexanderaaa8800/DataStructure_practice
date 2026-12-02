#include <iostream>

template <class T>
class Queue
{
    public:
    Queue(){}
    virtual ~Queue(){}
    virtual void Enqueue(const T& item)=0;
    virtual void Dequeue()=0;
    virtual bool isEmpty()=0;
    virtual bool isFull()=0;
    virtual T& getFront()=0;
    virtual void Print_Queue()=0;
};

template <class T>
class CircularQueue : public Queue<T>
{
    private:
    int front; int rear; int size; int maxSize;
    T* element;
    public:
    CircularQueue(int m=20):maxSize(m)
    {
        front=0;rear=0;size=0;
        element = new T[maxSize+1];
    }
    ~CircularQueue(){delete[] element;}

    void Enqueue(const T& item) override
    {
        if(isFull()){std::cout<<"Enqueue Error";return;}
        element[rear]=item;
        rear = (rear+1)%(maxSize+1);
        ++size;
    }
    void Dequeue() override
    {
        if(isEmpty()){return;}
        front = (front+1)%(maxSize+1);
        --size;
    }
    bool isEmpty() override
    {
        return (front==rear);
    }
    bool isFull() override
    {
        return (rear+1) % (maxSize+1) == front;
    }

    T& getFront() override
    {
        if(isEmpty()){throw std::out_of_range("CircularQueue::getFront: empty queue");}
        return element[front];
    }
    void Print_Queue() override//输出
    {
        // int pos=front;
        // while(pos!=rear)
        // {
        // std::cout<<element[pos];  std::cout<<std::endl;
        // pos=(pos+1)%maxSize;
        // }
        
        for(int i=0;i<size;i++)
        {
            std::cout<<element[(front+i)%(maxSize+1)];
            std::cout<<std::endl;
        }
    }
    int getSize(){return size;}
};

template <class T> 
class QueueNode
{
    public:
    T data{}; QueueNode<T>* link=nullptr;
    QueueNode(){data={};link=nullptr;}
    QueueNode(const T& item):data(item)
    {
        link=nullptr;
    }
};

template <class T>
class LinkQueue : public Queue<T>
{
    private:
    QueueNode<T>* front;    QueueNode<T>* rear;
    int size = 0;

    public:
    LinkQueue()
    {
        front = new QueueNode<T>();
        rear = front;
        size=0;
    }
    LinkQueue(const LinkQueue<T>& obj)
    {
        
        front = new QueueNode<T>(); rear = front;   size=0;
        QueueNode<T>* q=obj.front->link;
        while(q!=nullptr)
        {
            Enqueue(q->data);
            q = q->link;
        }
    }
    LinkQueue<T>& operator=(const LinkQueue<T>& obj)
    {
        if(this==&obj){return *this;}
        MakeEmpty();
        QueueNode<T>* q=obj.front->link;
        while(q!=nullptr)
        {
            Enqueue(q->data);
            q = q->link;
        }
        return *this;
    }
    ~LinkQueue()
    {
        MakeEmpty();
        delete front;
    }
    void Enqueue(const T& item) override
    {
        if(isFull()){std::cout<<"Enqueue Error";return;}
        QueueNode<T>*p = new QueueNode<T>(item);
        rear->link=p;
        rear=p;
        ++size;
    }
    void Dequeue() override
    {
        if(isEmpty()){return;}
        if(front->link==rear)
        {
            rear=front;
        }
        QueueNode<T>*p = front->link;
        front->link=p->link;
        delete p;
        --size;

    }
    bool isEmpty() override
    {
        // if(front==rear){return true;}
        // return false;
        return front==rear;

    }
    bool isFull() override {return false;}
    T& getFront() override
    {   if(isEmpty()){throw std::out_of_range("LinkQueue::getFront: empty queue");}
        return front->link->data;}
    void Print_Queue() override
    {
        if(isEmpty()){return;}
        QueueNode<T>* p=front->link;
        while(p!=nullptr)
        {
            std::cout<<p->data;
            std::cout<<" ";
            p = p->link;
        }
    }
    void MakeEmpty()
    {
    while(!isEmpty())
        {
            Dequeue();
        }
    rear = front;    // 显式保证，防御 Dequeue 以后被改动
    size = 0;
    }

};



