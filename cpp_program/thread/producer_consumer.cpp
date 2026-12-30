#include <iostream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>

using namespace std;

mutex mtx;
condition_variable cv;
bool done = false;
queue<int> q;

void producer()
{
    for( int i=0; i<25; i++)
    {
      unique_lock<mutex> lock(mtx);
      cv.wait( lock, [] () {
         return q.size() < 5 ;
      });
      cout<<"Produced data"<<endl;
      q.push(i);
      cv.notify_one();
    }
    { 
    lock_guard<mutex> lock(mtx);
    done = true;
    }
    cv.notify_one();
}

void consumer()
{
    while( true )
    {
    unique_lock<mutex> lock(mtx);
    cv.wait( lock, [] () { 
        return !q.empty() || done;
        });
    
    if( q.empty())
    break;
    cout<<"Received value:"<<q.front()<<endl;
    q.pop();
    cv.notify_one();
    }
}

int main()
{
    thread t1(producer);
    thread t2(consumer);
    t1.join();
    t2.join();
    return 0;
}
