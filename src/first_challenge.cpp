#include "first_challenge/first_challenge.hpp"
#include <stdio.h>
#include <math.h>

FirstChallenge::FirstChallenge() : Node("FirstChallenge")
{
    goal_dist_ = 1.0;
    velocity_ = 0.4;
    odom_sub_ = this->create_subscription<nav_msgs::msg::Odometry>("odom", 10, std::bind(&FirstChallenge::odometry_callback, this, std::placeholders::_1));
    cmd_vel_pub_ = this->create_publisher<geometry_msgs::msg::Twist>("cmd_vel", 10);
}

void FirstChallenge::odometry_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
{
    odom_ = *msg;
}

bool FirstChallenge::can_move()
{
    return odom_.has_value();
}

bool FirstChallenge::is_goal()
{
    if(calc_distance() >= goal_dist_) {
        return true;
    }
    return false;
}

double FirstChallenge::calc_distance()
{
    double x = odom_->pose.pose.position.x;
    double y = odom_->pose.pose.position.y;
    double dist = std::sqrt(x*x + y*y);
    return dist;
}

void FirstChallenge::run(float velocity, float omega)
{
    auto message = geometry_msgs::msg::Twist();
    if(is_goal() == true){
        message.linear.x = 0.0;
        message.angular.z = 0.0;
    }else{
        message.linear.x = velocity;
        message.angular.z = omega;
    }
    cmd_vel_pub_->publish(message);
}

void FirstChallenge::set_cmd_vel()
{
    if(can_move()){
        run(velocity_,0.0);
    }   
}