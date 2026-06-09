/*
muduo网络库主要提供两个类
tcpserver:编写服务器程序
tcpclient:用于编写客户端程序
epoll+线程池
好处:把网络I/O和业务代码区分开
               用户连接和断开   用户可读写事件

*/

#include<muduo/net/TcpServer.h>
#include<muduo/net/EventLoop.h>
#include<iostream>
using namespace std;
using namespace muduo;
using namespace muduo::net;

class ChatServer
{
public:
    ChatServer(EventLoop* loop,
            const InetAddress& listenAddr,
            const string& nameArg)
        :_server(loop,listenAddr,nameArg),_loop(loop)
        {
            //连接创建和断开回调
            _server.setConnectionCallback(
                [this](const TcpConnectionPtr& conn)
            {
                return this->onConnection(conn);
            }
        );
            //读写事件回调
            _server.setMessageCallback(
                [this](const TcpConnectionPtr&conn,Buffer *buffer,Timestamp time)
                {
                    return this->onMessage(conn,buffer,time);
                }
            );
            //设置服务器端的线程数量
            _server.setThreadNum(4);//1个I/O线程 3个work线程

        }
    
    //开启事件循环
    void start()
    {
        _server.start();
    }
private:
    void onConnection(const TcpConnectionPtr&  conn)
    {
        if(conn->connected())
        {
            cout<<conn->peerAddress().toIpPort()<<"->"<<conn->localAddress().toIpPort()<<"state:online"<<endl;          
        }
        else
        {
            cout<<conn->peerAddress().toIpPort()<<"->"<<conn->localAddress().toIpPort()<<"state:offline"<<endl;
            conn->shutdown();//close(fd)
        }
    }
    void onMessage(const TcpConnectionPtr& conn,
                Buffer* buffer,
                Timestamp time )
                {
                    string buf=buffer->retrieveAllAsString();
                    cout<<"recv data:"<<buf<<"time:"<<time.toString()<<endl;
                    conn->send(buf);
                }
    TcpServer _server;
    EventLoop *_loop;
    

};


int main()
{
    EventLoop loop;
    InetAddress addr("127.0.0.1",6000);
    ChatServer server(&loop,addr,"ChatServer");
    server.start();//listenfd epoll_ctl=>epoll;
    loop.loop();//epoll_wait()以阻塞方式等待新用户连接,已连接用户的读写事件等

    return 0;
}
