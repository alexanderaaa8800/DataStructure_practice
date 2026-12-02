#include <iostream>
#include "queue_template.cpp"
#include "stack_template.cpp"

static const int dx[8] = {-1,-1,0,1,1,1,0,-1};
static const int dy[8] = {0,1,1,1,0,-1,-1,-1};

struct Position
{
    int x;
    int y;
    Position(int a = 0,int b = 0):x(a),y(b){};
    bool operator==(const struct Position& other)const
    {
        if((this->x == other.x)&&(this->y == other.y))
        {
            return true;
        }
        else return false;
    }
    bool operator!=(const struct Position& other)const
    {
        if((this->x != other.x)||(this->y != other.y))
        {
            return true;
        }
        else return false;
    }

};
/*输出时输出(x,y)*/
std::ostream& operator<<(std::ostream &os,const struct Position& item)
{
    os<<"("<<item.x + 1<<","<<item.y + 1<<")";
    return os;
}


struct Pos_Dir
{
    struct Position pos_now;
    struct Position pos_prev;
    int dir;//dir是0到7的数字,0到7表示方向
    Pos_Dir(const struct Position& n,const struct Position& p,const int& d):pos_now(n),pos_prev(p),dir(d){}
    Pos_Dir(){}
};

std::ostream& operator<<(std::ostream &os,const struct Pos_Dir& item)
{
    os<<item.pos_now;
    return os;
}

struct originMaze
{
    int w;int h;
    int** O_maze;
    originMaze();
    void Print_O_maze();
};

originMaze::originMaze()
{
    std::cin >> h;
    std::cin >> w;
    O_maze = new int* [h];
    for(int i = 0;i < h; ++i)
    {
        O_maze[i] = new int [w];
    }
    for(int i = 0;i<h; ++i)
    {
        for(int j = 0; j<w ;j++)
        {
            std::cin >> O_maze[i][j];
        }
    }
}
void originMaze::Print_O_maze()
{
    for(int i = 0;i<h; ++i)
    {
        for(int j = 0; j<w ;j++)
        {
            std::cout << O_maze[i][j];
        }
        std::cout<<std::endl;
    }
}

class Maze
{
    private:
    int maze_h,maze_w; //长宽
    originMaze om;      //原迷宫
    int**   p_maze;     //加工后的迷宫
    bool Judege_pos_reachable(struct Position probe);         //判断probe是不是可到达的
    struct Position Find_Entrance();    //返回入口坐标
    struct Position Find_Exit();        //返回出口坐标
    struct Position Find_Nextpos();     //根据栈顶元素，返回下一个位置
    int Change_Nextdir(int item);
    void Init_p_maze();



    public:
    struct Position Entrance_pos;
    struct Position Exit_pos;
    LinkQueue<Pos_Dir> queue_pos;
    Maze(originMaze om);
    void solve_maze();
    void Print_Resultpos();
};

bool Maze::Judege_pos_reachable(struct Position probe)
{
    if(probe.x<0||probe.y<0||probe.x > maze_h-1||probe.y > maze_w -1){return false;}
    
     if(p_maze[probe.x][probe.y] == 0)
     {//std::cout<<"p_maze"<<probe.x<<","<<probe.y<<"=="<<p_maze[probe.x][probe.y];
        return true;}
    else {return false;}
}

struct Position Maze::Find_Entrance()
{
    return Position(0,0);
}

struct Position Maze::Find_Exit()
{
    return Position(maze_h - 1,maze_w - 1);
}

struct Position Maze::Find_Nextpos()
{
    struct Position tmp_pos;
    // int tmp_dir = queue_pos.getFront().dir;
    bool break_flag = true;
    while(break_flag)
    {   struct Position probe = Position(
                                queue_pos.getFront().pos_now.x + dx[queue_pos.getFront().dir],
                                queue_pos.getFront().pos_now.y + dy[queue_pos.getFront().dir]
                                );
        if(queue_pos.getFront().dir == 8){tmp_pos = queue_pos.getFront().pos_now; break_flag = false;return tmp_pos;}//8意思是8个方向都不行

        if(Judege_pos_reachable(probe))
        {
            tmp_pos = probe;
            queue_pos.getFront().dir = Change_Nextdir(queue_pos.getFront().dir);
            break_flag = false;
        }
        else
        {
            queue_pos.getFront().dir = Change_Nextdir(queue_pos.getFront().dir);
        }
    }
    
    
    return tmp_pos;

}

int Maze::Change_Nextdir(int item)
{
    if(item<0||item>7){std::cout<<"Maze::Change_Nextdir: Error!Need 1-7"<<" "<<item<<std::endl;return -1;}
    if(item == 8){std::cout<<"Maze::Change_Nextdir: input == 8"<<std::endl;return 8;}
    return item + 1;

}


void Maze::Init_p_maze()
{
    for(int i = 0;i<maze_h;i++)
    {
        for(int j=0; j<maze_w;j++)
        {
            p_maze[i][j]=om.O_maze[i][j];
        }
    }
    // p_maze[Entrance_pos.x][Entrance_pos.y] = 0;
    // p_maze[Exit_pos.x][Exit_pos.y] = 0;

}

Maze::Maze(originMaze origin):maze_h(origin.h),maze_w(origin.w),om(origin)
{
    p_maze = new int*[maze_h];
    for(int i=0; i<maze_h; ++i)
    {
        p_maze[i] = new int [maze_w];
    }
    Entrance_pos = Find_Entrance();
    Exit_pos = Find_Exit();
    Init_p_maze();//注意！Init_p_maze依赖Entrance和Exit
    queue_pos.MakeEmpty();

}
void Maze::solve_maze()
{
    //struct Position now_pos = Entrance_pos;
    queue_pos.Enqueue(Pos_Dir(Entrance_pos, Entrance_pos, 0));//将起点位置,方向入队
    p_maze[Entrance_pos.x][Entrance_pos.y] = 1;
    while( !queue_pos.isEmpty() && queue_pos.getFront().pos_now != Exit_pos)
    {
        struct Position next_pos = Find_Nextpos();
        if(queue_pos.getFront().dir == 8)//如果位置是8说明这个找完了，需要出队
        {
            queue_pos.Dequeue();
        }
        else
        {
            struct Position tmp_last_pos = queue_pos.getFront().pos_now;
            queue_pos.Enqueue(Pos_Dir(next_pos,tmp_last_pos,0));
            p_maze[next_pos.x][next_pos.y] = 1;
        }
        
    }

}
void Maze::Print_Resultpos()
{
    LinkStack<struct Position> print_stack;
    print_stack.Push(queue_pos.getFront().pos_now);
    while(print_stack.Top() != Find_Entrance())
    {
        // struct Position tmp_now =  queue_pos.getFront().pos_now;
        struct Position tmp_prev = queue_pos.getFront().pos_prev;
        while(tmp_prev != queue_pos.getFront().pos_now)
        {
            queue_pos.Dequeue();

        }
        print_stack.Push(tmp_prev);

    }
    print_stack.PopToRoot_output();
}
    

int main()
{
    originMaze A;
    Maze Ma(A);
    Ma.solve_maze();
    Ma.Print_Resultpos();
}