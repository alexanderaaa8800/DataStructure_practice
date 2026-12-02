#include "5.cpp"

struct HuffmanTreeNode
{
    char ch;
    int weight;
    HuffmanTreeNode(int w = 0,char c = '#'):ch(c),weight(w)
    {
    }
};

class Huffman//合成时，调用者放在左子树
{
private:
    
    
public:
    BinTreeNode<HuffmanTreeNode>* root = nullptr;
    Huffman(){}
    ~Huffman(){}



    void merge(const Huffman& other)
    {
        // HuffmanTreeNode* new_node = new HuffmanTreeNode( this->root->data.weight + other.root->data.weight );//根节点
        BinTreeNode<HuffmanTreeNode>* new_root = new BinTreeNode<HuffmanTreeNode>(HuffmanTreeNode( this->root->data.weight + other.root->data.weight ));
        new_root->rightChild = this->root;
        new_root->leftChild = other.root;
        this->root = new_root;
    }

    bool operator<(const Huffman& other)
    {
        return this->root->data.weight < other.root->data.weight;
    }


};


void create_huffman_list(char* str,int size, Huffman* huf_arr,int& valid_num)
{
    struct ch_type
    {
        int times=0;
        char ch='#';
    };
    int type_num = 0;
    ch_type tmp_ch_type[100];

    type_num = 1;
    tmp_ch_type[0].ch = str[0];
    tmp_ch_type[0].times = 1;
    for(int i=1;i<size;i++)
    {
        bool flag =false;
        char cur = str[i];
        for(int j=0;j<type_num;++j)
        {
            if(cur == tmp_ch_type[j].ch)
            {
                tmp_ch_type[j].times++;
                flag = true;
                break;
            }

        }
        if(flag == true){continue;}

        type_num++;
        tmp_ch_type[type_num-1].ch = cur;
        tmp_ch_type[type_num-1].times = 1;
        

    }

    
    for(int i=0;i<type_num;++i)
    {
        BinTreeNode<HuffmanTreeNode>* tmp = new BinTreeNode<HuffmanTreeNode>(HuffmanTreeNode(tmp_ch_type[i].times,tmp_ch_type[i].ch));
        huf_arr[i].root = tmp;
    }
    
    valid_num = type_num;

}



struct output_list 
{
    char ch = '#';
    int times = 0;
    int huf_code[100] = {-1};
    int code_length = 0;
    output_list()=default;
    output_list(char CH ,int TIMES ,int* HUF_code , int CODE_length):ch(CH),times(TIMES),code_length(CODE_length)
    {
        for(int i=0;i<code_length;++i)
        {
            huf_code[i] = HUF_code[i];
        }
    }

    bool operator<(const output_list& other)
    {
        return this->times > other.times;
    }

    friend std::ostream& operator<<(std::ostream& os,const output_list& item);

};

std::ostream& operator<<(std::ostream& os,const output_list& item)
{
    os<<item.ch<<" "<<item.times<<" ";
    for(int i=0;i<item.code_length;++i)
    {
        os<<item.huf_code[i];
    }
    return os;
}


void assist_print_reuslt(BinTreeNode<HuffmanTreeNode>* cur_node,int* huffman_code,const int& depth, const int& L_R_code,MinHeap<output_list>& output_heap)
{
    if(cur_node == nullptr){return;}
    huffman_code[depth-1] = L_R_code;
    if(cur_node->data.ch!='#')
    {
        // std::cout<<cur_node->data.ch<<" "<<cur_node->data.weight<<" ";
        // for(int i=0;i<depth;++i)
        // {
        //     std::cout<<huffman_code[i];
        // }
        // std::cout<<std::endl;

        output_heap.Insert(output_list(cur_node->data.ch,cur_node->data.weight,huffman_code,depth));

        return;
    }

    assist_print_reuslt(cur_node->leftChild,huffman_code,depth+1,1,output_heap);
    assist_print_reuslt(cur_node->rightChild,huffman_code,depth+1,0,output_heap);


}

void print_result(Huffman tree,MinHeap<output_list>& output_heap)
{
    if(tree.root->leftChild==nullptr&&tree.root->rightChild==nullptr)
    {
        int tmp[3] = {0};
        output_heap.Insert(output_list(tree.root->data.ch,tree.root->data.weight ,tmp,1));
        return;
    }

    int huffman_code[100] = {-1};
    assist_print_reuslt(tree.root->leftChild,huffman_code,1,1,output_heap);
    assist_print_reuslt(tree.root->rightChild,huffman_code,1,0,output_heap);
    
}







int main()
{
    MinHeap<Huffman> minheap(100);
    int num;
    std::cin>>num;
    
    char* str = new char[num];

    for(int i=0;i<num;++i)
    {
        std::cin>>str[i];
    }


    Huffman* huf_arr = new Huffman[num];

    int valid_num=0;

    create_huffman_list(str,num,huf_arr,valid_num);

    minheap.MakeHeapFromArr(huf_arr,valid_num);
    

    for(int i=0;i<valid_num-1;++i)
    {
        
        Huffman tmp_1 = minheap.min();
        minheap.RemoveMin();
        Huffman tmp_2 = minheap.min();
        minheap.RemoveMin();
        tmp_1.merge(tmp_2);
        minheap.Insert(tmp_1);
        
        
    }
    
    MinHeap<output_list> output_heap(100);
    print_result(minheap.min(),output_heap);

    for(int i=0;i<valid_num;++i)
    {
        output_list tmp = output_heap.min();
        std::cout<<tmp<<std::endl;
        output_heap.RemoveMin();
    }
    

}