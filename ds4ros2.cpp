#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/joy.hpp>
#include <fcntl.h>
#include <unistd.h>
#include <std_msgs/msg/bool.hpp>

class DS4Node : public rclcpp::Node
{
public:
    DS4Node() : Node("ds4_node")
    {
        pub_ = this->create_publisher<std_msgs::msg::Bool>("/sub_topic", 10);
        sub_ = this->create_subscription<sensor_msgs::msg::Joy>("joy", 10, std::bind(&DS4Node::callback, this, std::placeholders::_1));
    }

private:
    void callback(const sensor_msgs::msg::Joy::SharedPtr msg) {
        std_msgs::msg::Bool out;
        out.data = msg->buttons[0];   // Cross
        pub_->publish(out);
    }

    int fd_;
    rclcpp::Publisher<std_msgs::msg::Bool>::SharedPtr pub_;
    rclcpp::Subscription<sensor_msgs::msg::Joy>::SharedPtr sub_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DS4Node>());
    rclcpp::shutdown();
    return 0;
}
