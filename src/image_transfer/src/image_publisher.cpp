#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/image.hpp"
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

using namespace std::chrono_literals;

class ImagePublisher : public rclcpp::Node {
public:
    ImagePublisher() : Node("image_publisher") {
        publisher_ = this->create_publisher<sensor_msgs::msg::Image>("image_data", 10);
        timer_ = this->create_wall_timer(500ms, std::bind(&ImagePublisher::timer_callback, this));
        
        // 加载图像（确保路径正确）
        image_ = cv::imread("/home/ximeng/桌面/Week 3/1.png");
        if (image_.empty()) {
            RCLCPP_ERROR(this->get_logger(), "Enpty");
        }
    }

private:
    void timer_callback() {
        if (!image_.empty()) {
            auto msg = cv_bridge::CvImage(std_msgs::msg::Header(), "bgr8", image_).toImageMsg();
            publisher_->publish(*msg);
            RCLCPP_INFO(this->get_logger(), "Image published");
        }
    }

    rclcpp::TimerBase::SharedPtr timer_;
    rclcpp::Publisher<sensor_msgs::msg::Image>::SharedPtr publisher_;
    cv::Mat image_;
};

int main(int argc, char * argv[]) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ImagePublisher>());
    rclcpp::shutdown();
    return 0;
}