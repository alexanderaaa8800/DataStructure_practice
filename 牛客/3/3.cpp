//输入:
//元素个数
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
    void function(BinTreeNode<T>*& cur,int* arr_levelOrder,int* arr_inOrder,int size);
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
        std::cout<<q.front()->data<<" ";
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


void Find_InOrder_LR(int refrenceValue,
                    int* arr_inOrder,int num,
                    int*& left_arr,int*& right_arr,
                    int& left_num,int& right_num)
{
    int count_l=0,count_r=0;
    bool flag = false;//判断是否越过ref标志
    for(int i = 0;i<num;++i)
    {
        if(arr_inOrder[i] == refrenceValue){flag = true;continue;}

        if(!flag)
            {count_l++;}
        else{count_r++;}
    }
    int* tmp_l_arr = new int[count_l];
    int* tmp_r_arr = new int[count_r];
    for(int i = 0;i<count_l;++i)
    {
        tmp_l_arr[i] = arr_inOrder[i];
    }
    for(int i =0;i<count_r;++i)
    {
        tmp_r_arr[i] = arr_inOrder[count_l+1+i];
    }
    left_num = count_l;right_num = count_r;
    left_arr = tmp_l_arr;right_arr = tmp_r_arr;


}

void Find_PreOrder_LR(int* arr_preOrder,int num,int l_num,int r_num,int*& arr_l,int*& arr_r)
{
    int *tmp_l = new int[l_num];
    int *tmp_r = new int[r_num];
    for(int i = 0;i<l_num&&i<num-1;++i)
    {
        tmp_l[i] = arr_preOrder[i+1];
    }
    for(int i = 0;i<r_num&&l_num+i<num;++i)
    {
        tmp_r[i] = arr_preOrder[l_num+1+i];
    }
    arr_l = tmp_l;arr_r = tmp_r;

}

void Find_LevelOrder_LR(int* arr_levelOrder,
                        int* arr_inOrder_l,int* arr_inOrder_r,
                        int l_num,int r_num,int*& arr_levelOrder_l,
                        int*& arr_levelOrder_r)
{
    // if(l_num==0&&r_num==0){return}
    int* tmp_l_arr = new int[l_num];
    int* tmp_r_arr = new int[r_num];
    int l_index = 0;
    int r_index = 0;
    for(int i=0;i<l_num+r_num+1;++i)
    {
        bool skip_loop_flag = false;
        for(int j=0;j<l_num;++j)
        {
            if(arr_levelOrder[i]==arr_inOrder_l[j])
            {
                tmp_l_arr[l_index] = arr_levelOrder[i];
                l_index++;
                skip_loop_flag = true;
                continue;
            }
        }
        if(!skip_loop_flag)
        {
            for(int j=0;j<r_num;++j)
            {
                if(arr_levelOrder[i]==arr_inOrder_r[j])
                {
                    tmp_r_arr[r_index] = arr_levelOrder[i];
                    r_index++;
                    continue;
                }
            }
        }
            
    }
    arr_levelOrder_l = tmp_l_arr;
    arr_levelOrder_r = tmp_r_arr;

}







template <class T>
void BinTree<T>::function(BinTreeNode<T>*& cur,int* arr_levelOrder,int* arr_inOrder,int size)
{
    if(size == 0){return;}
    int ref = arr_levelOrder[0];
    cur = new BinTreeNode<T>(ref);

    int* arr_inOrder_left;int* arr_inOrder_right;
    int* arr_levelOrder_left;int* arr_levelOrder_right;
    int left_num;int right_num;
    Find_InOrder_LR(ref,arr_inOrder,size,arr_inOrder_left,arr_inOrder_right,left_num,right_num);
    Find_LevelOrder_LR(arr_levelOrder,arr_inOrder_left,arr_inOrder_right,left_num,right_num,arr_levelOrder_left,arr_levelOrder_right);

    function(cur->leftChild,arr_levelOrder_left,arr_inOrder_left,left_num);//左子树
    function(cur->rightChild,arr_levelOrder_right,arr_inOrder_right,right_num);//右子树
    delete[] arr_inOrder_left;
    delete[] arr_inOrder_right;
    delete[] arr_levelOrder_left;
    delete[] arr_levelOrder_right;
}


int main()
{   
    int tmp;
    std::cin>>tmp;

    int *tmp_arr1 = new int[tmp];
    for(int i = 0;i < tmp;++i)
    {
        std::cin>>tmp_arr1[i];
    }
    int *tmp_arr2 = new int[tmp];
    for(int i= 0;i < tmp;++i)
    {
        std::cin>>tmp_arr2[i];
    }

    BinTree<int> A(0);
    A.function(A.Root(),tmp_arr1,tmp_arr2,tmp);
    
    A.PreOrder(A.Root());std::cout<<std::endl;
    A.PostOrder(A.Root());
    delete[] tmp_arr1;
    delete[] tmp_arr2;

}