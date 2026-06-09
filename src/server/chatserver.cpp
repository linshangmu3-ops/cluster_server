#include "server/chat_server.hpp"
#include "server/public.hpp"
#include "server/chatservice.hpp"
#include <nlohmann/json.hpp>
#include<iostream>
#include<functional>
#include<string>
using namespace std;
using json=nlohmann::json;

ChatServer::ChatServer(EventLoop* loop,
            const InetAddress& listenAddr,
            const string& nameArg)
            :_server(loop,listenAddr,nameArg)
            ,_loop(loop)
{
    //注册链接回调
    //连接创建和断开回调
    _server.setConnectionCallback([this](const TcpConnectionPtr& conn)
    {
        return this->onConnection(conn);
    });
    //读写事件回调
    _server.setMessageCallback([this](const TcpConnectionPtr&conn,Buffer *buffer,Timestamp time)
    {
        return this->onMessage(conn,buffer,time);
    }
    );
    //设置服务器端的线程数量
    _server.setThreadNum(4);//1个I/O线程 3个work线程

};


//启动服务
void ChatServer::start()
{
    _server.start();
}

void ChatServer::onConnection(const TcpConnectionPtr&  conn)
    {
        //客户端断开连接;
        if(!conn->connected())
        {
            ChatService::instance()->clientCloseException(conn);//客户端异常关闭
            conn->shutdown();//close(fd)        
        }
       
    }
void ChatServer::onMessage(const TcpConnectionPtr& conn,
                Buffer* buffer,
                Timestamp time )
    {
        string buf=buffer->retrieveAllAsString();
        json js=json::parse(buf);//解析字符串,数据的反序列化
        //达到的目的:完全解耦网络模块代码和业务模块代码
        //通过js["msgid"]  获取=>业务handler,回调时可以把conn js time 传入业务handler
        auto msgHandler=ChatService::instance()->getHandler(js["msgid"].get<int>());
        //回调消息绑定好的事件处理器,来执行相应的业务处理
        msgHandler(conn,js,time);
    }
