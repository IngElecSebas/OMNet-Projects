#include <omnetpp.h>
#include <map>
#include "Packet_m.h"

using namespace omnetpp;

class Switch : public cSimpleModule
{
  private:
    std::map<int, Packet*> pendingPackets;   // id -> paquete original
    int packetCounter = 0;
    // Contadores globales (por host destino)
    int forwardedPerPort[4] = {0,0,0,0};
    int queriesToController = 0;

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};

Define_Module(Switch);

void Switch::initialize()
{
    packetCounter = 0;
    for (int i=0;i<4;i++) forwardedPerPort[i]=0;
    queriesToController = 0;
}

void Switch::handleMessage(cMessage *msg)
{
    if (msg->getArrivalGate()->isName("in")) {
        // Llega un paquete desde un host
        Packet *originalPkt = check_and_cast<Packet *>(msg);

        // Copia ligera (solo header) para consulta
        Packet *headerCopy = new Packet("headerQuery");
        headerCopy->setSrc(originalPkt->getSrc());
        headerCopy->setDst(originalPkt->getDst());
        headerCopy->setPayload("HEADER_QUERY");

        packetCounter++;
        headerCopy->setKind(packetCounter);
        pendingPackets[packetCounter] = originalPkt;
        queriesToController++;

        send(headerCopy, "outController");
    }
    else if (msg->getArrivalGate()->isName("inController")) {
        // Respuesta del controller: destino es el puerto
        Packet *response = check_and_cast<Packet *>(msg);
        int packetId = response->getKind();
        int outPort  = response->getDst();

        auto it = pendingPackets.find(packetId);
        if (it != pendingPackets.end()) {
            Packet *originalPkt = it->second;
            if (outPort >=0 && outPort < gateSize("out")) {
                send(originalPkt, "out", outPort);
                if (outPort>=0 && outPort<4) forwardedPerPort[outPort]++; // contar
            } else {
                delete originalPkt;
            }
            pendingPackets.erase(it);
        }
        delete response;
    }
}

void Switch::finish()
{
    EV << "=== Switch Summary ===\n";
    EV << "Queries to controller: " << queriesToController << "\n";
    EV << "Forwarded to port 0: " << forwardedPerPort[0] << "\n";
    EV << "Forwarded to port 1: " << forwardedPerPort[1] << "\n";
    EV << "Forwarded to port 2: " << forwardedPerPort[2] << "\n";
    EV << "Forwarded to port 3: " << forwardedPerPort[3] << "\n";

    // Si quedara algo pendiente (no debería), liberar memoria
    for (auto &kv : pendingPackets) delete kv.second;
    pendingPackets.clear();
}
