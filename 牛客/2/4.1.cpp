#include <iostream>
#include "queue_template.cpp"
#include "stack_template.cpp"
static const int dx[8] = {-1, 0, -1, 1, 1, 1, 0, -1};
static const int dy[8] = {-1,-1,  0,-1, 0, 1, 1,  1};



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


struct Pos_Prev
{
    struct Position pos_now;
    struct Position pos_prev;
    Pos_Prev(const struct Position& n,const struct Position& p):pos_now(n),pos_prev(p){}
    Pos_Prev(){}
};

std::ostream& operator<<(std::ostream &os,const struct Pos_Prev& item)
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
    Position** Path;
    void Init_Path();

    public:
    struct Position Entrance_pos;
    struct Position Exit_pos;
    LinkQueue<Position> queue_pos;
    Maze(originMaze om);
    bool solve_maze();
    void Print_Resultpos();
};

void Maze::Init_Path()//-1,-1是没有东西
{
    Path = new Position*[maze_h];
    for(int i=0; i<maze_h; ++i)
    {
        Path[i] = new Position [maze_w];
    }
    for(int i=0;i<maze_h;++i)
    {
        for(int j=0;j<maze_w;++j)
        {
            Path[i][j] = Position(-1,-1);
        }
    }
}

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
    return Position(maze_h - 1,maze_w - 1);
}

struct Position Maze::Find_Exit()
{

    return Position(0,0);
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
    Init_Path();
    queue_pos.MakeEmpty();


}
bool Maze::solve_maze()
{
    //struct Position now_pos = Entrance_pos;
    queue_pos.Enqueue(Entrance_pos);//将起点位置,方向入队
    p_maze[Entrance_pos.x][Entrance_pos.y] = 1;
    while( !queue_pos.isEmpty() && queue_pos.getFront() != Exit_pos)
    {
        struct Position cur = queue_pos.getFront();
        int dir = 0;
        while(dir != 8)
        {
            Position probe(cur.x + dx[dir],cur.y + dy[dir]);
            if(!Judege_pos_reachable(probe))
            {
                dir = Change_Nextdir(dir);
            }
            else
            {
                queue_pos.Enqueue(probe);
                Path[probe.x][probe.y] = cur;
                p_maze[probe.x][probe.y] = 1;
                dir = Change_Nextdir(dir);
            }

        }
        queue_pos.Dequeue();

        
    }
    if(queue_pos.getFront() == Exit_pos){return true;}
    else return false;

}

void Maze::Print_Resultpos()
{

    LinkStack<Position> print_stack;
    Position p = Exit_pos;
    while(p!=Entrance_pos)
    {
        print_stack.Push(p);
        p = Path[p.x][p.y];
    }
    print_stack.Push(Entrance_pos);
    print_stack.PopToRoot_output();

}
    

int main()
{
    originMaze A;
    Maze Ma(A);
    if(Ma.solve_maze())
    {
        Ma.Print_Resultpos();
    }
    else{std::cout<<"迷宫无解"<<std::endl;}

}