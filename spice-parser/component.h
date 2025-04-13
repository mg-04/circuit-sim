#include <vector>
#include <string>

class Node;
class Component;

class Component {
    public:
        Component();

        inline void setName(const std::string& name) {this->name = name;};
        inline std::string getName() const {return name;};

        inline void setPositiveNode(Node* node) {positiveNode = node;}
        inline void setNegativeNode(Node* node) {negativeNode = node;}

        std::vector<Component> getNeighbors() const;

    private:
        Node* positiveNode;
        Node* negativeNode;

        std::string name;
};

class Node {
    public:
        Node();
        Node(int id, const std::vector<Component>& components, double voltage=0);

        inline void addComponent(Component& component) {components.push_back(component);}
        inline void setVoltage(double voltage) {this->voltage = voltage;}
        inline int getId() const {return id;}
        inline double getVoltage() const {return voltage;}
        inline std::vector<Component> getComponents() const {return components;}

    private:
        int id;
        double voltage;
        std::vector<Component> components;
};


class VoltageSource : public Component {
    public:
        VoltageSource();
        VoltageSource(double voltage);

    private:
        double voltage;
};

class CurrentSource : public Component {
    public:
        CurrentSource();
        CurrentSource(double current);

    private:
        double current;
};

class Resistor : public Component {
    public:
        Resistor();
        Resistor(double resistance);

    private:
        double resistance;
};

class Capacitor : public Component {
    public:
        Capacitor();
        Capacitor(double capacitance, double initialCondition=0);

        inline void setInitialCondition(double initialCondition) {this->initialCondition = initialCondition;}
    private:
        double capacitance;
        double initialCondition;
};

class Inductor : public Component {
    public:
        Inductor();
        Inductor(double inductance, double initialCondition=0);

        inline void setInitialCondition(double initialCondition) {this->initialCondition = initialCondition;}

    private:
        double inductance;
        double initialCondition;
};

class Diode : public Component {
    public:
        Diode();

    private:
};

