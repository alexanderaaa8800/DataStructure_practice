#include <iostream>
#include "queue_template.cpp"
#include <string>
enum class State
{
    A,
    N,
    S,
    Error,
    None
};

void process(LinkQueue<std::string> &str_queue)
{
    LinkQueue<std::string> number_queue;
    State tmp_state = State::None;
    while(true)
    {
        std::string tmp_str;
        tmp_str = str_queue.getFront();
        if(tmp_state==State::None)
        {   
            if(tmp_str=="A"||tmp_str=="a")
                {
                    tmp_state = State::A;
                    str_queue.Dequeue();
                    continue;
                }
            else if(tmp_str=="N"||tmp_str=="n")
                {
                    tmp_state = State::N;
                    continue;
                }
            else if(tmp_str=="S"||tmp_str=="s")
                {
                    tmp_state = State::S;
                    continue;
                }
            else 
                {
                    tmp_state = State::Error;
                    continue;
                }
        }
        else if(tmp_state==State::A)
        {
            number_queue.Enqueue(tmp_str);
            tmp_state = State::None;
            str_queue.Dequeue();
            continue;
        }
        else if(tmp_state==State::N)
        {
            if(number_queue.isEmpty()==true)
            {
                std::cout<<"无病人就诊"<<std::endl;
            }
            else
            {
            std::cout<<"病历号为";
            std::cout << number_queue.getFront();
            std::cout<<"的病人就诊"<<std::endl;
            number_queue.Dequeue();
            }

            tmp_state = State::None;
            str_queue.Dequeue();
            continue;
        }

        else if(tmp_state == State::S)
        {
            std::cout<<"今天不再接收病人排队，下列排队的病人依次就诊：";
            number_queue.Print_Queue();
            break;
        }

        else if(tmp_state == State::Error)
        {
            std::cout<<"输入命令不合法！"<<std::endl;
            tmp_state = State::None;
            str_queue.Dequeue();
            continue;
        }
    }

}
 
void str_queue_input(LinkQueue<std::string>& queue)
{
    while(true)
    {
        std::string tmp_str;
        std::cin >> tmp_str;

        queue.Enqueue(tmp_str);
        if(tmp_str=="s"||tmp_str=="S")  {break;}
    }

}

int main()
{
    
    LinkQueue<std::string> str_queue;
    str_queue_input(str_queue);
    process(str_queue);
    
}