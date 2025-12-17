#include <memory>
#include <string>
#include <vector>

#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/joy.hpp"

using std::placeholders::_1;

class PS4Reader : public rclcpp::Node
{
    public:
        PS4Reader() : Node("ps4_reader")
        {
            subscription_ = this->create_subscription<sensor_msgs::msg::Joy>(
                "joy", 10, std::bind(&PS4Reader::joy_callback, this, _1));
            RCLCPP_INFO(this->get_logger(), "読み取り開始");
        }
    private:
        void joy_callback(const sensor_msgs::msg::Joy & msg) const
        {
            if(msg.axes.size() < 2 || msg.buttons.size() < 4){
                return;
            }

            float left_stick_x = msg.axes[0];
            float left_stick_y = msg.axes[1];

            int cross_button = msg.buttons[0];

            float left_stick_dgree = std::atan2(left_stick_y, left_stick_x) * 180.0 / M_PI;
            RCLCPP_INFO(this->get_logger(), "左スティック: (%.2f, %.2f) 角度: %.2f | X Button: %d",
                        left_stick_x, left_stick_y, left_stick_dgree, cross_button);
        }

    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr subscription_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<PS4Reader>());
    rclcpp::shutdown();
    return 0;
}