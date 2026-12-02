#include <iostream>
#include "stack_template.cpp"

enum class Direction
{
    Down,
    Left,
    Up,
    Right,
    NeedBack
};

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
/*输出时输出y x*/
std::ostream& operator<<(std::ostream &os,const struct Position& item)
{
    os<<item.y<<" "<<item.x;
    return os;
}


struct Pos_Dir
{
    struct Position pos;
    Direction dir;
    Pos_Dir(const struct Position& p,const Direction& d):pos(p),dir(d){}
};
std::ostream& operator<<(std::ostream &os,const struct Pos_Dir& item)
{
    os<<item.pos;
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
    std::cin >> w;
    std::cin >> h;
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
    struct Pos_Dir Find_Nextpos();     //根据栈顶元素，返回下一个位置
    Direction Change_Nextdir(Direction item);
    void Init_p_maze();



    public:
    struct Position Entrance_pos;
    struct Position Exit_pos;
    LinkStack<struct Pos_Dir> stack_pos;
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
    for(int i = 0; i < maze_h; ++i)
    {
        for(int j = 0; j < maze_w; ++j)
        {
            if(om.O_maze[i][j] == 3)
            {
                return Position(i,j);
            }
        }
    }
    return Position();
}

struct Position Maze::Find_Exit()
{
    for(int i = 0; i < maze_h; ++i)
    {
        for(int j = 0; j < maze_w; ++j)
        {
            if(om.O_maze[i][j] == 4)
            {
                return Position(i,j);
            }
        }
    }
    return Position();
}

struct Pos_Dir Maze::Find_Nextpos()
{
    struct Position tmp = stack_pos.Top().pos;
    // Direction tmp_dir = stack_pos.Top().dir;
    
    bool break_flag = true;
    while(break_flag)
    {   struct Position probe = tmp;
           switch(stack_pos.Top().dir)
        {
            case Direction::Down:
                probe.x = probe.x + 1;
                if(!Judege_pos_reachable(probe))
                {
                    stack_pos.Top().dir = Change_Nextdir(Direction::Down);
                }
                else
                {
                    tmp = probe;
                    stack_pos.Top().dir = Change_Nextdir(stack_pos.Top().dir);
                    //tmp.x=tmp.x+1;
                    // stack_pos.Top().dir=Direction::Down;
                    break_flag = false;
                }
                break;

            case Direction::Left:
                probe.y = probe.y - 1;
                if(!Judege_pos_reachable(probe))
                {
                    stack_pos.Top().dir = Change_Nextdir(Direction::Left);
                }
                else
                {
                    tmp = probe;
                    stack_pos.Top().dir = Change_Nextdir(stack_pos.Top().dir);
                    //tmp.y = tmp.y - 1;
                    // tmp_dir=Direction::Left;
                    break_flag = false;
                }
                break;

            case Direction::Up:
                probe.x = probe.x - 1;
                if(!Judege_pos_reachable(probe))
                {
                    stack_pos.Top().dir = Change_Nextdir(Direction::Up);
                }
                else
                {
                    tmp = probe;
                    stack_pos.Top().dir = Change_Nextdir(stack_pos.Top().dir);
                    //tmp.x=tmp.x-1;
                    // tmp_dir=Direction::Up;
                    break_flag = false;
                }
                break;

            case Direction::Right:
                probe.y = probe.y + 1;
                if(!Judege_pos_reachable(probe))
                {
                    stack_pos.Top().dir = Change_Nextdir(Direction::Right);
                }
                else
                {
                    tmp = probe;
                    stack_pos.Top().dir = Change_Nextdir(stack_pos.Top().dir);
                    //tmp.y=tmp.y+1;
                    // tmp_dir=Direction::Right;
                    break_flag = false;
                }
                break;

            case Direction::NeedBack: //不改tmp坐标,表示无路可走，需要弹栈
                break_flag = false;
                // tmp_dir=Direction::NeedBack;
                break;

        }
    }
    
    return Pos_Dir(tmp,stack_pos.Top().dir);

}

Direction Maze::Change_Nextdir(Direction item)
{
    switch(item)
    {
        case Direction::Down:
            return Direction::Left;
            break;
        case Direction::Left:
            return Direction::Up;
            break;
        case Direction::Up:
            return Direction::Right;
            break;
        case Direction::Right:
            return Direction::NeedBack;
            break;
        case Direction::NeedBack:
            return Direction::NeedBack;
            break;
    }
    return Direction::NeedBack;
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
    p_maze[Entrance_pos.x][Entrance_pos.y] = 0;
    p_maze[Exit_pos.x][Exit_pos.y] = 0;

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
    stack_pos.PopToRoot();

}
void Maze::solve_maze()
{
    struct Position now_pos = Entrance_pos;
    stack_pos.Push(Pos_Dir(Entrance_pos , Direction::Down));//将起点位置,方向压入栈 
    p_maze[Entrance_pos.x][Entrance_pos.y] = 1;
    while( !stack_pos.isEmpty() && stack_pos.Top().pos != Exit_pos)
    {
        
        Pos_Dir next_pos = Find_Nextpos();
        if(next_pos.pos == stack_pos.Top().pos)
        {
            //p_maze[next_pos.pos.x][next_pos.pos.y] = 0; 
            stack_pos.Pop();
            // stack_pos.Top().dir = Change_Nextdir(stack_pos.Top().dir);
        }
        else
        {
            // struct Position old_pos = stack_pos.Top().pos;
            stack_pos.Push(Pos_Dir(next_pos.pos,Direction::Down));
            p_maze[next_pos.pos.x][next_pos.pos.y] = 1;
            // std::cout<<stack_pos.Top()<<"   ";
        }
        
        
    }

}
void Maze::Print_Resultpos()
{
    LinkStack<Pos_Dir> print_tmp;
    while(!stack_pos.isEmpty())
    {
        print_tmp.Push(stack_pos.Top());
        stack_pos.Pop();
    }
    print_tmp.PopToRoot_output();
}

int main()
{
    originMaze A;
    Maze Ma(A);
    Ma.solve_maze();
    Ma.Print_Resultpos();
}