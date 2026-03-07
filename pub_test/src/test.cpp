#include <chrono>
#include <memory>
#include <vector>
#include <string>
#include <cmath> // sin 함수 사용을 위해 필요

#include "geometry_msgs/msg/vector3_stamped.hpp"
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/float32_multi_array.hpp"

class TestNode : public rclcpp::Node
{
public:
  TestNode() : Node("test_node")
  {
    publisher_ = this->create_publisher<std_msgs::msg::Float32MultiArray>("walk2interface", 10);

        //     self.pub_solver_respond = self.create_publisher(
        //     Vector3Stamped, "/solver_answer", 10
        // )
    sub_ = this->create_subscription<geometry_msgs::msg::Vector3Stamped>(
      "/solver_answer",
      10,
      std::bind(&TestNode::_on_answer, this, std::placeholders::_1)
    );
    timer_ = this->create_wall_timer(
      std::chrono::milliseconds(10),
      std::bind(&TestNode::timer_callback, this)
    );
  }

private:
  float actuator_cmd_18 = 0.0f;
  float actuator_cmd_20 = 0.0f;
  rclcpp::Subscription<geometry_msgs::msg::Vector3Stamped>::SharedPtr sub_;

  // void _on_answer(geometry_msgs::msg::Vector3Stamped msg)
  // {
  //   if(msg.vector.z == 0)
  //   {
  //     RCLCPP_ERROR(this->get_logger(),"FEASIBLITY FAIL");
  //   }
  //   else
  //   {
  //     actuator_cmd_18 = msg.vector.x;
  //     actuator_cmd_20 = msg.vector.y;
  //   }

  // };

  void _on_answer(geometry_msgs::msg::Vector3Stamped msg)
{
  RCLCPP_INFO(
    this->get_logger(),
    "[solver_answer] received | x: %.4f, y: %.4f, z(feasible): %.1f",
    msg.vector.x,
    msg.vector.y,
    msg.vector.z
  );

  if (msg.vector.z == 0.0f)
  {
    RCLCPP_ERROR(this->get_logger(), "[solver_answer] FEASIBILITY FAIL");
  }
  else
  {
    actuator_cmd_18 = msg.vector.x;
    actuator_cmd_20 = msg.vector.y;

    RCLCPP_INFO(
      this->get_logger(),
      "[solver_answer] Updated actuator_cmd_18: %.4f, actuator_cmd_20: %.4f",
      actuator_cmd_18,
      actuator_cmd_20
    );
  }
};
  void timer_callback()
  {
    static auto last_print_time = std::chrono::steady_clock::now();
    static int loop_count = 0;
    loop_count++;

    auto msg = std_msgs::msg::Float32MultiArray();

    // ---------------------------------------------------------
    // 세로(Height) 23 x 가로(Width) 6 행렬 (Float32MultiArray)
    // 데이터 구조: [ID, Torque, Pos, Vel, Kp, Kd] 형태가 23개
    // ---------------------------------------------------------
    int height_rows = 6; // 모터 개수 (Row)
    int width_cols = 5;   // 속성 개수 (Col)

    // Layout 설정
    msg.layout.dim.resize(2);

    msg.layout.dim[0].label = "height";
    msg.layout.dim[0].size = height_rows;
    msg.layout.dim[0].stride = height_rows * width_cols;

    msg.layout.dim[1].label = "width";
    msg.layout.dim[1].size = width_cols;
    msg.layout.dim[1].stride = width_cols;

    msg.layout.data_offset = 0;

    // Data 공간 확보 (총 138개)
    msg.data.resize(height_rows * width_cols);

    // float amplitude = 3.14f;
    float frequency = 0.02f;

    static float time_counter_ = 0.0f;
    time_counter_ += frequency;

    // float target_pos = amplitude * std::sin(time_counter_);

    int data_idx = 0;

    for (int r = 0; r < height_rows; r++)
    {
      // Col 0: target_torque
      msg.data[data_idx++] = 0.0f;

      msg.data[data_idx++] = 0.0f;
      // if(r==0){
      //   msg.data[data_idx++] = actuator_cmd_18;
      // }
      // else
      // {
      //   msg.data[data_idx++] = actuator_cmd_20;
      // }

      // Col 2: target_vel
      msg.data[data_idx++] = 0.0f;

      // Col 3: kp
      msg.data[data_idx++] = 40.0f;

      // Col 4: kd
      msg.data[data_idx++] = 0.99f;
    }

    auto current_time = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed = current_time - last_print_time;

    if (elapsed.count() >= 1.0)
    {
        double hz = loop_count / elapsed.count();

        // 터미널에 현재 Hz 출력
        RCLCPP_INFO(this->get_logger(), "Current Control Loop Rate: %.2f Hz", hz);

        // 변수 초기화
        last_print_time = current_time;
        loop_count = 0;
    }

    for(int i = 0; i < height_rows; i++)
    {
      RCLCPP_INFO(this->get_logger(), "%d : %.3f", i, msg.data[i * width_cols + 1]);
    }

    publisher_->publish(msg);
  }

  rclcpp::Publisher<std_msgs::msg::Float32MultiArray>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TestNode>());
  rclcpp::shutdown();
  return 0;
}
