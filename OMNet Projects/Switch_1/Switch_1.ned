import ned.IdealChannel;


//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
//
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
//
//
// TODO documentation
//
simple Switch
{
    @display("i=abstract/switch,,0");
    gates:
        output out[];
        output outController;
        input in[];
        input inController;
}

//
// TODO documentation
//
simple Controller
{
    @display("i=block/control,,0");
    gates:
        output out;
        input in;
}

//
// TODO documentation
//
simple Node
{
    @display("i=block/rxtx,,0");
    gates:
        output out;
        input in;
}

//
// TODO documentation
//
network Network
{
    @display("bgb=552,200,,,0");
    submodules:
        switch: Switch {
            @display("p=307,71");
        }
        Node1: Node {
            @display("p=164,34");
        }
        Node3: Node {
            @display("p=164,160");
        }
        Node2: Node {
            @display("p=450,34");
        }
        Node4: Node {
            @display("p=473,164");
        }
        controller: Controller {
            @display("p=307,164");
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

