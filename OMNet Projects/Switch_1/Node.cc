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
    std::vector<int> destinosEnviados;                // Registra destino de cada paquete enviado
    std::map<int, int> origenesRecibidos;             // Registra cuántos paquetes recibió de cada origen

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
        // Construir paquete con destino aleatorio != nodeId
        Packet *pkt = new Packet("dataPacket");
        pkt->setSrc(nodeId);

        int numNodes = 4;
        int dst;
        do { dst = intrand(numNodes); } while (dst == nodeId);

        pkt->setDst(dst);
        pkt->setPayload("Hello from node");

        send(pkt, "out");
        sentCount++;
        destinosEnviados.push_back(dst);

        // Bubble local
        char texto[96];
        sprintf(texto, "Node %d\nEnviados: %d\nRecibidos: %d", nodeId, sentCount, recvCount);
        bubble(texto);

        scheduleAt(simTime() + exponential(2.0), sendEvent);
    } else {
        // Recepción
        auto *pkt = check_and_cast<Packet *>(msg);
        recvCount++;
        origenesRecibidos[pkt->getSrc()]++; // Aumenta el contador según el origen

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

    // Detalle de destinos a donde envió paquetes
    EV << "Sent destinations:" << endl;
    std::map<int, int> enviosPorDestino;
    for(int dst : destinosEnviados) enviosPorDestino[dst]++;
    for(auto &ent : enviosPorDestino)
        EV << "  To node " << ent.first << ": " << ent.second << endl;

    // Detalle de orígenes de paquetes recibidos
    EV << "Received from:" << endl;
    for(auto &kv : origenesRecibidos)
        EV << "  From node " << kv.first << ": " << kv.second << endl;

    cancelAndDelete(sendEvent);
}
