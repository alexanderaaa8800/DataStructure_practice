#include <iostream>
#include <string>
#include <iostream>

template<class T>
class stack
{
protected:
    stack(){}
    virtual ~stack(){};
    virtual bool isEmpty()const=0 ;
    virtual bool isFull()const=0;
    virtual void Push(const T& x)=0;
    virtual void Pop()=0;
    virtual void Pop_output()=0;
    virtual void PopToRoot()=0;
    virtual void PopToRoot_output()=0;
    virtual T& Top()const=0;

};


template<class T>
class SeqStack : public stack<T>
{
    private:
        T *first; int maxSize; int top;//成员变量
    public:
        SeqStack():maxSize(10)
        {
            first = new T[maxSize];
            top = -1;
        }
        SeqStack(const int& x):maxSize(x)
        {
            first = new T[maxSize];
            top = -1;
        }
        SeqStack(const SeqStack& obj)
        {
            if(this==(&obj)){return;}
            this-> first = new T[obj.maxSize];
            for(int i=0;i<obj.maxSize;++i)
            {
                first[i] = obj.first[i];
            }
            this-> maxSize = obj.maxSize;
            this->top = obj.top;
        }
        SeqStack& operator=(const SeqStack& obj)
        {
            if(this==(&obj)){return *this;}
            this-> first = new T[obj.maxSize];
            for(int i=0;i<obj.maxSize;++i)
            {
                first[i] = obj.first[i];
            }
            this-> maxSize = obj.maxSize;
            this->top = obj.top;
            return *this;
        }
        ~SeqStack()
        {
            delete[] first;
        }
        int getTop(){return top;}
        int getMaxSize(){return maxSize;}

        bool isEmpty() const
        {
            return top == -1;
        }
        bool isFull()const
        {
            return top == maxSize-1;
        }
        void Push(const T& x)
        {
            if(isFull()){resize(2*(this->maxSize));}
            top++;
            first[top] = x ;
        }
        void Pop()
        {
            if(isEmpty()){return;}
            --top;
        }
        void Pop_output()
        {
            if(isEmpty()){return;}
            T temp=Top();
            std::cout<<temp<<std::endl;
            Pop();
        }

        // void Pop()
        // {
        //     if(isEmpty()){throw "stack is empty";}
        //     top--;
        //     return true;
        // }
        void PopToRoot()
        {
            if(isEmpty()){return;}
            while(!isEmpty())
            {
                Pop();
            }
            return;
        }
        void PopToRoot_output()
        {
            if(isEmpty()){return;}
            while(!isEmpty())
            {
                Pop_output();
            }
            return;
        }

        T& Top()const
        {
            if(isEmpty()){throw "seq_stack is empty";}

            return first[top];
        }

        SeqStack& resize(int size)
        {
            T* old_first = this->first;
            this->first=new T[size];
            for(int i=0;i<this->top + 1;i++)
            {
                this->first[i] = old_first[i];
            }
            this->maxSize=size;
            delete[] old_first;
            return *this;
        }

};

template<class T>
class LinkNode
{
    public:
        T data{};
        LinkNode* next=nullptr;
        LinkNode(const T& d):data(d){}
        LinkNode(LinkNode* ptr):next(ptr){}
        LinkNode(const T& d,LinkNode* ptr):data(d),next(ptr){}
        
};

template<class T>
class LinkStack : public stack<T>
{
    private:
        LinkNode<T>* head=nullptr; int size = 0;//成员变量
    public:
        LinkStack(){}
        LinkStack(const LinkStack& obj)
        {
            
            if(this==(&obj)){return;}
            if(obj.isEmpty()){return;}
            head = new LinkNode<T>(obj.head->data);
            size=1;
            LinkNode<T>* p=this->head;
            for(LinkNode<T>* q=obj.head->next;q!=nullptr;q=q->next)
            {
                LinkNode<T>* newnode = new LinkNode<T>(q->data);
                p->next = newnode;
                p=p->next;
                ++size;
            }
        }
        ~LinkStack()
        {
            PopToRoot();
        }
        int getSize(){return size;}
        bool isEmpty()const
        {
            if(head==nullptr){return true;}
            else {return false;}
        }
        bool isFull()const
        {
            return false;
        }

        void Push(const T& x)
        {
            LinkNode<T>* newnode = new LinkNode<T>(x);
            newnode ->next = head;
            head=newnode;
            ++size;
        }
        void Pop()
        {
            if(isEmpty()){return;}
            LinkNode<T>* p = head;
            head = head->next;
            delete p;
            --size;
        }

        void Pop_output()
        {
            if(isEmpty()){return;}
            T temp=Top();
            std::cout<<temp<<std::endl;
            Pop();
        }

        void PopToRoot()
        {
            if(isEmpty()){return;}
            while(!isEmpty())
            {
                Pop();
            }
            return;
        }
        void PopToRoot_output()
        {
            if(isEmpty()){return;}
            while(!isEmpty())
            {
                Pop_output();
            }
            return;
        }
       T& Top()const
       {
            if(isEmpty()){throw "link_stack is empty";}
            return head->data;
       }

};




bool process(std::string str);

int main()
{
    std::string str;
    std::cin>>str;
    

    if(process(str)){std::cout<<"匹配"<<std::endl;}
    else{std::cout<<"不匹配";}

}

bool process(std::string str)
{
    LinkStack<char> Bracket_stack;
    for(int i=0;i<str.length();i++)
    {
        switch(str[i])
        {
            case '(':
            case'[':
            case'{':
                Bracket_stack.Push(str[i]);
                break;

            case ')':
                if(Bracket_stack.isEmpty()){return false;}
                if(Bracket_stack.Top()=='(')
                    {
                    Bracket_stack.Pop();    
                    }
                break;    
            case ']':
                if(Bracket_stack.isEmpty()){return false;}
                if(Bracket_stack.Top()=='[')
                    {
                     
                    Bracket_stack.Pop();    
                    }
                break;    
            case '}':
                if(Bracket_stack.isEmpty()){return false;}
                if(Bracket_stack.Top()=='{')
                    {

                    Bracket_stack.Pop();    
                    }
                break;    
            default:
                    break;
        }             
    }

if(Bracket_stack.isEmpty()){return true;}
else {return false;}

}