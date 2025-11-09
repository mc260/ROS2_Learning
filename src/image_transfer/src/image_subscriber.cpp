#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>


class ImageSubscriber : public rclcpp::Node {
public:
    ImageSubscriber() : Node("image_subscriber") {

        subscription_ = this->create_subscription<sensor_msgs::msg::Image>(
            "image_data", 10, std::bind(&ImageSubscriber::image_callback, this, std::placeholders::_1));

        // 输出节点启动信息
        RCLCPP_INFO(this->get_logger(), "Starting 'image_data'");
    }

private:
    // 图像消息回调函数：当收到新图像消息时自动调用
    void image_callback(const sensor_msgs::msg::Image::SharedPtr msg) {
        // 输出接收到的消息信息
        RCLCPP_INFO(this->get_logger(), "Received image: width=%d, height=%d, encoding=%s",
                   msg->width, msg->height, msg->encoding.c_str());

        try {

            // 使用 cv_bridge 将 ROS2 图像消息转换为 OpenCV 图像格式
            // cv_bridge::toCvCopy 创建图像的副本
            // - "bgr8": 目标图像编码格式（BGR颜色，8位每通道）
            cv_bridge::CvImagePtr cv_ptr = cv_bridge::toCvCopy(msg, "bgr8");

            // 使用 OpenCV 显示图像
            cv::imshow("Received Image", cv_ptr->image);

            cv::waitKey(1);

        } catch (cv_bridge::Exception& e) {
            // 如果图像格式转换失败，捕获异常并输出错误信息
            RCLCPP_ERROR(this->get_logger(), "CV bridge worse: %s", e.what());
        }
    }

    // 成员变量声明
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr subscription_;  // 图像订阅者
};


int main(int argc, char * argv[]) {
    // 初始化 ROS2
    rclcpp::init(argc, argv);

    // 创建图像订阅节点等待和处理消息）
    // rclcpp::spin 会使节点保持运行，持续监听话题消息
    rclcpp::spin(std::make_shared<ImageSubscriber>());

    // 清理资源,优化内存
    rclcpp::shutdown();

    // 程序正常退出
    return 0;
}