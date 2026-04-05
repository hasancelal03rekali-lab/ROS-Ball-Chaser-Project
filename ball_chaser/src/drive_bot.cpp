#include "ros/ros.h"
#include "geometry_msgs/Twist.h"
#include "ball_chaser/DriveToTarget.h"

// ROS Publisher'ı global olarak tanımlıyoruz ki callback içinden erişebilelim
ros::Publisher motor_command_publisher;

// Servis çağrıldığında çalışacak fonksiyon
bool handle_drive_request(ball_chaser::DriveToTarget::Request& req,
                          ball_chaser::DriveToTarget::Response& res) {

    ROS_INFO("DriveToTarget Request received - linear_x:%1.2f, angular_z:%1.2f", (float)req.linear_x, (float)req.angular_z);

    // Motor komutunu oluştur ve istenen hızları ata
    geometry_msgs::Twist motor_command;
    motor_command.linear.x = req.linear_x;
    motor_command.angular.z = req.angular_z;

    // Hız komutunu robota yayınla
    motor_command_publisher.publish(motor_command);

    // Geri bildirim mesajını (feedback) oluştur
    res.msg_feedback = "Hiz komutu gonderildi - linear_x: " + std::to_string(req.linear_x) + " , angular_z: " + std::to_string(req.angular_z);
    ROS_INFO_STREAM(res.msg_feedback);

    return true;
}

int main(int argc, char** argv) {
    // ROS düğümünü (node) başlat
    ros::init(argc, argv, "drive_bot");
    ros::NodeHandle n;

    // Motor komutlarını yayınlayacağımız nesneyi tanımla (Topic: /cmd_vel)
    motor_command_publisher = n.advertise<geometry_msgs::Twist>("/cmd_vel", 10);

    // Servisi tanımla ve callback fonksiyonuna bağla (Service: /ball_chaser/command_robot)
    ros::ServiceServer service = n.advertiseService("/ball_chaser/command_robot", handle_drive_request);

    ROS_INFO("Robot surus servisi (drive_bot) hazir.");

    ros::spin();
    return 0;
}
