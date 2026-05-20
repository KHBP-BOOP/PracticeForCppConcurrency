//创建std::jthread匿名对象，导致任务变为同步
//lambda未捕获/传入需要的变量
//std::packaged_task<返回类型(形参类型列表)>
//std::shared_future未传入类型参数

//注意std::async的使用
//若以引用形式捕获FutReceiveKey，需注意FutReceiveKey生命周期问题，移动语义更好



#include <iostream>
#include <thread>
#include <future>
#include <mutex>
#include <condition_variable>
#include <string>
#include <chrono>


struct AnalysisReport {
    std::string user;
    std::string status;
};


std::mutex shutdown_mtx;
std::condition_variable cv_shutdown;
bool is_shutdown = false;


AnalysisReport parseData(std::string raw) {
    std::this_thread::sleep_for(std::chrono::milliseconds(500)); // 模拟耗时
    // 简单模拟解析
    if (raw.find("danger") != std::string::npos) {
        return AnalysisReport{"Neo", "danger"};
    }
    return AnalysisReport{"Unknown", "safe"};
}

void LogModule(std::shared_future<AnalysisReport> sf) {
    AnalysisReport anaRep = sf.get();
    std::cout << "User:" << anaRep.user << std::endl;
    std::cout << "Status:" << anaRep.status << std::endl;
}

void AlertModule(std::shared_future<AnalysisReport> sf) {
    AnalysisReport anaRep = sf.get();
    if (anaRep.status == "danger") {
        std::cout << "ALERTING!" << std::endl;
    }
}

void GatewayPipeline() {
    std::promise<std::string> PromReceiveKey;
    std::future<std::string> FutReceiveKey{PromReceiveKey.get_future()};

    std::future<std::string> Stage1 = std::async(std::launch::async, [](std::future<std::string> fut) -> std::string {
        fut.get();
        // start receiving
        // ...

        return "{'user': 'Neo', 'status': 'danger'}";
    }, std::move(FutReceiveKey));

    std::this_thread::sleep_for(std::chrono::seconds(2));
    PromReceiveKey.set_value("KEY-2026");



    
    std::packaged_task<AnalysisReport(std::string)> TaskGetReport{parseData};
    std::future<AnalysisReport> FutGetReport = TaskGetReport.get_future();
    std::jthread getReportThread{std::move(TaskGetReport), Stage1.get()};

    std::shared_future<AnalysisReport> ShaFutGetReport = FutGetReport.share();
    std::jthread logThread{LogModule, ShaFutGetReport};
    std::jthread alertThread{AlertModule, ShaFutGetReport};


    {
        std::unique_lock<std::mutex> ul{shutdown_mtx};
        cv_shutdown.wait(ul, []{ return is_shutdown; });
    }

    return;
}

void testGatewayPipeline() {

    std::this_thread::sleep_for(std::chrono::seconds(5));
    std::jthread testThread{[]{
        {
            std::unique_lock<std::mutex> ul{shutdown_mtx};
            is_shutdown = true;
        }
        cv_shutdown.notify_all();
    }};

    GatewayPipeline();

    return;
}