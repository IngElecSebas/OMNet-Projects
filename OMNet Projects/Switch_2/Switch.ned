import ned.IdealChannel;

simple Switch
{
    @display("i=abstract/switch,,0");
    gates:
        output out[];
        output outController;
        input in[];
        input inController;
}

simple Controller
{
    @display("i=block/control,,0");
    gates:
        output out;
        input in;
}

simple Node
{
    @display("i=block/rxtx,,0");
    gates:
        output out;
        input in;
}

network Network
{
    @display("bgb=552,200,,,0;i=block/network2,,0");
    submodules:
        switch: Switch {
            @display("p=307,71");
        }
        Node1: Node {
            @display("p=164,34;i=block/rxtx");
        }
        Node3: Node {
            @display("p=164,160;i=block/rxtx");
        }
        Node2: Node {
            @display("p=450,34;i=block/rxtx");
        }
        Node4: Node {
            @display("p=450,160;i=block/rxtx");
        }
        controller: Controller {
            @display("p=307,164;i=block/control");
        }
    connections:
        Node1.out --> IdealChannel --> switch.in++;
        Node3.out --> IdealChannel --> switch.in++;
        Node2.out --> IdealChannel --> switch.in++;
        Node4.out --> IdealChannel --> switch.in++;
        switch.out++ --> IdealChannel --> Node1.in;
        switch.out++ --> IdealChannel --> Node3.in;
        switch.out++ --> IdealChannel --> Node4.in;
        switch.out++ --> IdealChannel --> Node2.in;
        switch.outController --> IdealChannel --> controller.in;
        controller.out --> IdealChannel --> switch.inController;
}

