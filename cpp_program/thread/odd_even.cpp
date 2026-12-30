#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>


#define MAX 100

using namespace std;


int Number = 1;
mutex mtx;
condition_variable cv;

void oddNumber()
{
    while(true)
    {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, []() { return Number > MAX  || Number % 2 != 0 ; } );
        
        if( Number > MAX )
        break;
        
        cout<<"Odd Number:"<<Number<<endl;
        Number++;
        cv.notify_one();
    }
    
}


void evenNumber()
{
    while(true)
    {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, []() { return Number > MAX  || Number % 2 == 0 ; } );
        
        if( Number > MAX)
        break;
        
        cout<<"Even Number:"<<Number<<endl;
        Number++;
        cv.notify_one();
    }
    
}

int main()
{
    thread t1(oddNumber);
    thread t2(evenNumber);
    
    t1.join();
    t2.join();
    return 0;
}
