#include "stack_template.cpp"
#include "list.cpp"
#include <string>
enum class charType{
    L_round_brackets,     //◊Û‘≤¿®∫≈()
    L_square_brackets,    //◊Û∑Ω¿®∫≈[]
    L_angle_brackets,     //◊Ûº‚¿®∫≈<>
    L_curly_braces,       //◊Ûª®¿®∫≈{}
    R_round_brackets,     //”“‘≤¿®∫≈()
    R_square_brackets,    //”“∑Ω¿®∫≈[]
    R_angle_brackets,     //”“º‚¿®∫≈<>
    R_curly_braces,       //”“ª®¿®∫≈{}
    other,              //∆‰À˚◊÷∑˚
};

enum class MatchResult {
    Balanced,        // ∆•≈‰≥…π¶
    ExtraRight,      // ”“¿®∫≈∂‡”‡
    ExtraLeft,       // ◊Û¿®∫≈ £”‡
    Mismatch,        // ¿‡–Õ≤ª∆•≈‰
    // InvalidChar      // ∑«∑®◊÷∑˚
};

class ErrorNode
{
    private:
        int error_pos_from;
        int error_pos_to;
        std::string error_str;
        MatchResult error_type;
    public:
        ErrorNode(const int &pf,const int &pt,const std::string &s,MatchResult t):error_pos_from(pf),error_pos_to(pt),error_str(s),error_type(t){};
        ErrorNode(){}
        friend std::ostream& operator<<(std::ostream& os ,const ErrorNode& obj);
};
std::ostream& operator<<(std::ostream& os ,const ErrorNode& obj)
{
    switch(obj.error_type)
    {
        case MatchResult::Mismatch:
            os<<"◊Û”“¿®∫≈≤ª∆•≈‰,≥ˆœ÷:"<<obj.error_str<<"¥ÌŒÛŒª÷√from:"<<obj.error_pos_from+1<<" to:"<<obj.error_pos_to+1;
            break;
        case MatchResult::ExtraLeft:
            os<<"◊Û¿®∫≈∂‡”‡, £”‡:"<<obj.error_str<<"¥ÌŒÛŒª÷√from:"<<obj.error_pos_from+1<<" to:"<<obj.error_pos_to+1;
            break;
        case MatchResult::ExtraRight:
            os<<"”“¿®∫≈∂‡”‡, £”‡:"<<obj.error_str<<"¥ÌŒÛŒª÷√from:"<<obj.error_pos_from+1<<" to:"<<obj.error_pos_to+1;
            break;
        case MatchResult::Balanced:
            os<<"Œ¥∂®“Â––Œ™,‘À––ø…ƒ‹¥ÌŒÛ";
            break;
    }
    return os;
}

class bracket_stack_node
{
    private:
        int left_pos;
        charType left_type;
    public:
        bracket_stack_node(int i,charType t):left_pos(i),left_type(t){}
        charType getCharType(){return left_type;}
        int getPos(){return left_pos;}
        friend std::ostream& operator<<(std::ostream& os, const bracket_stack_node& obj);
};
std::ostream& operator<<(std::ostream& os, const bracket_stack_node& obj)
{return os;}


class BracketMatching
{
    private:
    std::string sample="asdf(1234{sfd(oo){}wr}#$#@{-+*[*+()]})(";
    std::string text_=sample;
    LinkStack<bracket_stack_node> Bracket_Stack;
    List<ErrorNode> ErrorList;
    charType whitch_type(const char& ch)
    {
        switch(ch)
        {
            case '(':
                return charType::L_round_brackets;
                break;
            case '[':
                return charType::L_square_brackets;
                break;
            case '<':
                return charType::L_angle_brackets;
                break;
            case '{':
                return charType::L_curly_braces;
                break;
            case ')':
                return charType::R_round_brackets;
                break;
            case ']':
                return charType::R_square_brackets;
                break;
            case '>':
                return charType::R_angle_brackets;
                break;
            case '}':
                return charType::R_curly_braces;
                break;
            default:
                return charType::other;
                break;
        }

    }
    

    public:
    BracketMatching():ErrorList(),Bracket_Stack(){}
    void checkBalanced()
    {
        ErrorList.MakeEmpty();
        const std::string& str=text_;
        for(int i=0;i<str.size();i++)
        {

            char ch = str[i];
            charType ch_type = whitch_type(ch);
            switch(ch_type)
            {
                case charType::other:
                    break;
                case charType::L_round_brackets: case charType::L_square_brackets: 
                case charType::L_angle_brackets : case charType::L_curly_braces:
                    Bracket_Stack.Push(bracket_stack_node(i,ch_type));
                    break;
                case charType::R_round_brackets: case charType::R_square_brackets: 
                case charType::R_angle_brackets : case charType::R_curly_braces:
                    Process_L_R(ch_type,i);
                    break;

            }
        }
        Process_stack_empty();

    }

    void Process_L_R(charType right_type,int right_pos)
    {
        if(Bracket_Stack.isEmpty())
        {
            ErrorList.tail_insert(ErrorNode(right_pos,right_pos,std::string(1, TypetoChar(right_type)),MatchResult::ExtraRight));
            return;
        }//”“¿®∫≈∂‡”‡
        if(static_cast<int>(right_type)-static_cast<int>(Bracket_Stack.Top().getCharType())==4)//∆•≈‰
        {   
            Bracket_Stack.Pop();
            return;
        }
        if(static_cast<int>(right_type)-static_cast<int>(Bracket_Stack.Top().getCharType())!=4)//≤ª∆•≈‰
        {
            ErrorList.tail_insert(ErrorNode
                                    (Bracket_Stack.Top().getPos(),
                                    right_pos,
                                    std::string(1, TypetoChar((Bracket_Stack.Top().getCharType())))+TypetoChar(right_type),
                                    MatchResult::Mismatch)
                            );
            Bracket_Stack.Pop();
            return;
        }
        std::cout<<"‘À––¥ÌŒÛ"<<std::endl;

    }

    void Process_stack_empty()
    {
        if(Bracket_Stack.isEmpty()){return;}
        while(!Bracket_Stack.isEmpty())
        {
            ErrorList.tail_insert(ErrorNode
                                    (Bracket_Stack.Top().getPos(),
                                    Bracket_Stack.Top().getPos(),
                                    std::string(1, TypetoChar((Bracket_Stack.Top().getCharType()))),
                                    MatchResult::ExtraLeft)
                                );
            Bracket_Stack.Pop();
        }
    }
    void print_error()
    {
        if(ErrorList.IsEmpty()){return;}
        ErrorList.output();
    }

    char TypetoChar(charType i)
    {
        switch(i)
        {
            case charType::L_round_brackets:
                return '(';
                break;
            case charType::L_square_brackets:
                return '[';
                break;
            case charType::L_angle_brackets:
                return '<';
                break;
            case charType::L_curly_braces:
                return '{';
                break;
            case charType::R_round_brackets:
                return ')';
                break;
            case charType::R_square_brackets:
                return ']';
                break;
            case charType::R_angle_brackets:
                return '>';
                break;
            case charType::R_curly_braces:
                return '}';
                break;

        }
        return '~';
    }

    bool isBalanced()
    {
        checkBalanced();
        if(ErrorList.IsEmpty()){return true;}
        else return false;
    }
    void input()
    {
        std::string temp;
        std::cin>>temp;
        text_=temp;
    }

    void input(std::string s)
    {
        text_=s;
    }
    void output()
    {
        if(isBalanced()){std::cout<<"∆•≈‰"<<std::endl;}
        else {print_error();}
    }

};

int main()
{
    BracketMatching A;
    A.output();
    A.input("()()");
    A.output();
}