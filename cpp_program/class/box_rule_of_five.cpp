#include <iostream>
#include <utility>

using namespace std;

class Box
{
    int *data = nullptr;
    public:
    Box()
    {
        cout<<"Box Default Constructor"<<endl;
    }
    Box(int size)
    {
        cout<<"Box Parameterized Constructor"<<endl;
        data = new int(size);
        cout<<"Value is :"<<*data<<endl;
    }
    Box( const Box& other)
    {
        cout<<"copy constructor called"<<endl;
        data = new int(*other.data);
        cout<<"data:"<<*data<<endl;
    }
    Box& operator= ( const Box& other)
    {
        if( this == &other)
        {
            return *this;
        }
        delete data;
        data = new int(*other.data);
        
        return *this;
    }
    Box ( Box&& other) noexcept
    {
        cout<<"move constructor called"<<endl;
        data = other.data; 
        other.data = nullptr;
    }
    Box& operator=( Box&& other) noexcept
    {
        if( this == &other)
        {
            return *this;
        }
        cout<<"Move Assignment called"<<endl;
        delete data;
        data = other.data;
        other.data = nullptr;
        
        return *this;
    }
    ~Box()
    {
        cout << "Box Destructor called"<<endl;
        delete data;
    }
    void show() const
    {
        cout<<"Data value:"<<*data<<endl;
    }
};

int main()
{
    Box a(5);
    Box b(a);              // copy constructor
    Box c(1);
    c = a;                 // copy assignment
    Box d(std::move(a));   // move constructor
    Box e(2);
    e = std::move(b);      // move assignment

    c.show();              // 5
    d.show();              // 5
    e.show();              // 5
    return 0;
}
