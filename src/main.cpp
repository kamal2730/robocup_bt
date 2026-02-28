#include <behaviortree_cpp/bt_factory.h>
#include <behaviortree_cpp/loggers/groot2_publisher.h>
#include <rclcpp/rclcpp.hpp>
#include <ament_index_cpp/get_package_share_directory.hpp>

class LifecycleControl : public BT::SyncActionNode {
public:
    LifecycleControl(const std::string& name, const BT::NodeConfig& config)
        : BT::SyncActionNode(name, config) {}

    static BT::PortsList providedPorts() {
        return { BT::InputPort<std::string>("module_name") };
    }

    BT::NodeStatus tick() override {
        auto blackboard = config().blackboard;
        auto node_ptr = blackboard->get<rclcpp::Node::SharedPtr>("node");
        
        if (!node_ptr) {
            return BT::NodeStatus::FAILURE;
        }

        std::string module;
        if (!getInput("module_name", module)) {
            return BT::NodeStatus::FAILURE;
        }

        auto active_nodes = node_ptr->get_node_names();
        bool found = false;
        for (const auto& name : active_nodes) {
            if (name == "/" + module || name == module) {
                found = true;
                break;
            }
        }

        if (found) {
            RCLCPP_INFO(node_ptr->get_logger(), "Module [%s] is ACTIVE", module.c_str());
            return BT::NodeStatus::SUCCESS;
        } else {
            RCLCPP_WARN(node_ptr->get_logger(), "Module [%s] NOT FOUND in graph", module.c_str());
            return BT::NodeStatus::FAILURE;
        }
    }
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto nh = std::make_shared<rclcpp::Node>("robocup_bt_executor");

    BT::BehaviorTreeFactory factory;
    factory.registerNodeType<LifecycleControl>("LifecycleControl");

    auto blackboard = BT::Blackboard::create();
    blackboard->set("node", nh);

    try {
        std::string pkg_path = ament_index_cpp::get_package_share_directory("robocup_bt");
        std::string xml_path = pkg_path + "/trees/main_tree.xml";
        
        auto tree = factory.createTreeFromFile(xml_path, blackboard);
        BT::Groot2Publisher publisher(tree);

        while (rclcpp::ok()) {
            tree.tickWhileRunning();
            rclcpp::spin_some(nh);
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    } catch (const std::exception& e) {
        RCLCPP_ERROR(nh->get_logger(), "BT Error: %s", e.what());
    }
    rclcpp::shutdown();
    return 0;
}