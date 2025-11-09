#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"            // ROS2 图像消息类型
#include <cv_bridge/cv_bridge.h>                // OpenCV 和 ROS 图像格式转换桥接
#include <opencv2/opencv.hpp>

// 使用时间字面量
using namespace std::chrono_literals;

// 定义图像发布节点类，ROS2 的 Node 类
class ImagePublisher : public rclcpp::Node {
public:
    ImagePublisher() : Node("image_publisher") {

        publisher_ = this->create_publisher<sensor_msgs::msg::Image>("image_data", 10);
        // 创建发布者，用于发布图像消息
        // - "image_data": 发布的话题名称
        // - 10: 消息队列大小（缓存的消息数量）


        timer_ = this->create_wall_timer(500ms, std::bind(&ImagePublisher::timer_callback, this));
        // 创建定时器，每500毫秒触发一次回调函数
        // std::bind: 将成员函数绑定为回调函数


        image_ = cv::imread("/home/ximeng/桌面/Week3/1.png");


        // 检查图像
        if (image_.empty()) {
            RCLCPP_ERROR(this->get_logger(), "Enpty");
        } else {
            // 图像加载成功
            RCLCPP_INFO(this->get_logger(), "right_image size: %dx%d",
                       image_.cols, image_.rows);
        }
    }

private:
    // 定时器回调函数：定期发布图像消息
    void timer_callback() {
        if (!image_.empty()) {


            // 使用 cv_bridge 将 OpenCV 图像转换为 ROS2 图像消息
            // 参数说明：
            // - std_msgs::msg::Header(): 创建空的消息头（可以添加时间戳、帧ID等信息）
            // - "bgr8": 图像编码格式（BGR颜色，8位每通道）
            // - image_: 要转换的OpenCV图像
            auto msg = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", image_).toImageMsg();

            // 发布图像消息到指定话题
            publisher_->publish(*msg);


            // 输出日志信息，确认消息已发布
            RCLCPP_INFO(this->get_logger(), "ture_publish 'image_data'");


        } else {

            RCLCPP_WARN(this->get_logger(), "Enpty");
        }
    }


    // 成员变量声明
    rclcpp::TimerBase::SharedPtr timer_;        // 定时器，用于定期发布消息
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;  // 图像发布者
    cv::Mat image_;
};


// 主函数：程序入口点
int main(int argc,char * argv[]) {

    // 初始化 ROS2 客户端库
    rclcpp::init(argc, argv);


    // 创建图像发布节点并开始旋转（等待和处理消息）
    // std::make_shared: 创建智能指针管理的节点对象
    rclcpp::spin(std::make_shared<ImagePublisher>());

    // 清理资源,优化内存
    rclcpp::shutdown();

    return 0;
}