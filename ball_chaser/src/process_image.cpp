#include "ros/ros.h"
#include "ball_chaser/DriveToTarget.h"
#include <sensor_msgs/Image.h>
#include <cmath>

ros::ServiceClient client;

void drive_robot(float lin_x, float ang_z) {
    ball_chaser::DriveToTarget srv;
    srv.request.linear_x = lin_x;
    srv.request.angular_z = ang_z;
    if (!client.call(srv)) {
        ROS_ERROR("Servis cagrilamadi!");
    }
}

void process_image_callback(const sensor_msgs::Image img) {
    long long total_column = 0;
    int white_pixel_count = 0;

    for (int row = 0; row < img.height; row++) {
        for (int col = 0; col < img.width; col++) {
            int i = (row * img.step) + (col * 3);
            if (img.data[i] > 240 && img.data[i+1] > 240 && img.data[i+2] > 240) {
                total_column += col;
                white_pixel_count++;
            }
        }
    }

    if (white_pixel_count == 0) {
        drive_robot(0.0, 0.0);
    } else {
        float ball_center = (float)total_column / white_pixel_count;
        float image_center = img.width / 2.0;
        float error = image_center - ball_center;

        float adaptation = 1.0 / (1.0 + (white_pixel_count / 1500.0));
        float Kp_angular = 0.005 * adaptation;
        float Kp_linear = 0.6;

        if (std::abs(error) < (img.width * 0.04)) error = 0;

        float angular_z = error * Kp_angular;

        if (white_pixel_count > (img.height * img.width / 15)) {
            drive_robot(0.0, 0.0);
        } else {
            float linear_x = Kp_linear / (1.0 + std::abs(angular_z));
            drive_robot(linear_x, angular_z);
        }
    }
}

int main(int argc, char** argv) {
    ros::init(argc, argv, "process_image");
    ros::NodeHandle n;
    client = n.serviceClient<ball_chaser::DriveToTarget>("/ball_chaser/command_robot");
    ros::Subscriber sub = n.subscribe("/camera/rgb/image_raw", 10, process_image_callback);
    ros::spin();
    return 0;
}
