#include "component.h"

Component::Component() : positiveNode(), negativeNode(), name("") {}

Node::Node() : id(0), voltage(0), components() {}

Node::Node(int id, const std::vector<Component>& components, double voltage) : id(id), voltage(voltage), components(components) {}

VoltageSource::VoltageSource() : voltage(0) {}
VoltageSource::VoltageSource(double voltage) : voltage(voltage) {}

CurrentSource::CurrentSource() : current(0) {}
CurrentSource::CurrentSource(double current) : current(current) {}

Resistor::Resistor() : resistance(0) {}
Resistor::Resistor(double resistance) : resistance(resistance) {}

Capacitor::Capacitor() : capacitance(0) {}
Capacitor::Capacitor(double capacitance, double initialCondition) : capacitance(capacitance), initialCondition(initialCondition) {}

Inductor::Inductor() : inductance(0) {}
Inductor::Inductor(double inductance, double initialCondition) : inductance(inductance), initialCondition(initialCondition) {}
