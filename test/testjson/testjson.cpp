#include <nlohmann/json.hpp>
#include<vector>
#include <map>
#include <iostream>
#include<string>
using namespace std;


// 为了方便，可以定义一个别名
using json = nlohmann::json;

#if 0
void func1()
{
     json j;
    
     

    // 像使用关联数组一样为它赋值
    j["msg_type"] = "2";
    j["from"] = "zhang san";
    j["to"] = "li si";
    j["msg"] = "hello,what are you doing now?";
    //转成字符串类型
     string sendBuf=j.dump();   //json数据对象=>序列化json字符串 把数据通过网络发送
    std::cout<<sendBuf.c_str()<<std::endl;
}
#endif
//容器序列化
string func2()  
{
    json js;
    vector<int> vec;
    vec.push_back(1);
    vec.push_back(2);
    vec.push_back(3);
    js["list"]=vec;
    map<int,string> m;
    m.insert({1,"aaa"});
    m.insert({2,"bbb"});
    m.insert({3,"ccc"});
    js["name"]=m;
    cout<<js<<endl;
    string sendBuf=js.dump();
    return sendBuf;

}

int main() {
    //反序列化
    auto recvbuf=func2();
    json jsbuf=json::parse(recvbuf);
    vector<int> vec=jsbuf["list"];//js对象里的数组类型直接放入vector容器中
    for(int &v:vec)
    {
        cout<<v<<" ";
    }
    cout<<endl;

    map<int,string>mymap=jsbuf["name"];
    for(auto &p:mymap)
    {
        cout<<p.first<<" "<<p.second<<" ";
    }
    cout<<endl;

#if 0
    // 访问数据
    std::string name = j["name"];
    int age = j["age"];
    std::cout << "Name: " << name << ", Age: " << age << std::endl;

    // 序列化：将 JSON 对象转换为字符串，参数 4 表示缩进为4个空格
    std::string serialized_string = j.dump(4);
    std::cout << "Serialized JSON:\n" << serialized_string << std::endl;

    // 反序列化：从字符串解析 JSON
    std::string json_string = R"({"city": "Beijing", "zipcode": 100000})";
    json parsed_json = json::parse(json_string);
    std::string city = parsed_json["city"];
    std::cout << "Parsed city: " << city << std::endl;
#endif

    return 0;
}