#include <omnetpp.h>
#include <vector>
#include <map>
#include "Packet_m.h"

using namespace omnetpp;

class Node : public cSimpleModule
{
  private:
    cMessage *sendEvent = nullptr;
    int nodeId = -1;
    int sentCount = 0;
    int recvCount = 0;
    std::vector<int> destinosEnviados;
    std::map<int, int> origenesRecibidos;

    int burstSize = 5; // Tamaño de la ráfaga

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};

Define_Module(Node);

void Node::initialize()
{
    std::string nombre = getName();
    if (nombre == "Node1")        nodeId = 0;
    else if (nombre == "Node2")  nodeId = 1;
    else if (nombre == "Node3")  nodeId = 2;
    else if (nombre == "Node4")  nodeId = 3;

    sendEvent = new cMessage("sendEvent");
    scheduleAt(simTime() + exponential(1.0), sendEvent);
}

void Node::handleMessage(cMessage *msg)
{
    if (msg->isSelfMessage()) {
        // Elige destino una vez para la ráfaga
        int numNodes = 4;
        int dst;
        do { dst = intrand(numNodes); } while (dst == nodeId);

        // Envía una ráfaga de burstSize paquetes
        for (int i=0; i<burstSize; ++i) {
            Packet *pkt = new Packet("dataPacket");
            pkt->setSrc(nodeId);
            pkt->setDst(dst);
            pkt->setPayload("Hello from node");

            send(pkt, "out");
            sentCount++;
            destinosEnviados.push_back(dst);
        }

        // Bubble local
        char texto[96];
        sprintf(texto, "Node %d\nEnviados: %d\nRecibidos: %d", nodeId, sentCount, recvCount);
        bubble(texto);

        // Nueva ráfaga futura
        scheduleAt(simTime() + exponential(2.0), sendEvent);
    } else {
        // Recepción
        auto *pkt = check_and_cast<Packet *>(msg);
        recvCount++;
        origenesRecibidos[pkt->getSrc()]++;

        char texto[96];
        sprintf(texto, "Node %d\nEnviados: %d\nRecibidos: %d", nodeId, sentCount, recvCount);
        bubble(texto);

        delete pkt;
    }
}

void Node::finish()
{
    // Resumen individual en consola
    EV << "=== Node " << nodeId << " Summary ===" << endl;
    EV << "Sent: " << sentCount << endl;
    EV << "Received: " << recvCount << endl;

    std::map<int, int> enviosPorDestino;
    for(int dst : destinosEnviados) enviosPorDestino[dst]++;
    EV << "Sent destinations:" << endl;
    for(auto &ent : enviosPorDestino)
        EV << "  To Node " << ent.first << ": " << ent.second << endl;

    EV << "Received from:" << endl;
    for(auto &kv : origenesRecibidos)
        EV << "  From Node " << kv.first << ": " << kv.second << endl;

    cancelAndDelete(sendEvent);
}
