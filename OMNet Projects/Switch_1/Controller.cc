#include <omnetpp.h>
#include "Packet_m.h"

using namespace omnetpp;

class Controller : public cSimpleModule
{
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;

  private:
    int mapDestToPort(int dst);
};

Define_Module(Controller);

void Controller::initialize()
{
    EV << "Controller initialized" << endl;
}

void Controller::handleMessage(cMessage *msg)
{
    Packet *headerQuery = check_and_cast<Packet *>(msg);

    int src = headerQuery->getSrc();
    int dst = headerQuery->getDst();
    int packetId = headerQuery->getKind();

    EV << "Controller received header query for packet ID: " << packetId
       << ", src: " << src << ", dst: " << dst << endl;

    // Determinar puerto de salida basado en destino
    int outputPort = mapDestToPort(dst);

    // Crear respuesta para el switch
    Packet *response = new Packet("controllerResponse");
    response->setSrc(src); // Mantener origen original
    response->setDst(outputPort); // Indica puerto de salida
    response->setKind(packetId); // Mismo ID para correlación
    response->setPayload("FORWARD_INSTRUCTION");

    EV << "Controller instructs switch to forward packet ID: " << packetId
       << " to output port: " << outputPort << endl;

    send(response, "out");
    delete headerQuery;
}

int Controller::mapDestToPort(int dst)
{


    switch(dst) {
        case 0: return 0; // hacia tranceiver
        case 1: return 1; // hacia tranceiver1
        case 2: return 3; // hacia tranceiver2 (ajustar según conexiones en NED)
        case 3: return 2; // hacia tranceiver3 (ajustar según conexiones en NED)
        default: return 0;
    }
}
