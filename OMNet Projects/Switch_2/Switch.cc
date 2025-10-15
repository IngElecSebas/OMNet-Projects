#include <omnetpp.h>
#include <map>
#include <vector>
#include <set>
#include <utility>
#include "Packet_m.h"

using namespace omnetpp;

// Prototipos de estructuras para claridad
typedef std::pair<int,int> FlowKey;

class Switch : public cSimpleModule
{
  private:
    std::map<int, FlowKey> consultaIdToFlow;                // idControllerResponde -> FlowKey (src,dst)
    std::map<FlowKey, std::vector<Packet*>> bufferPorFlujo; // Buffer de paquetes pendientes por flujo
    std::map<FlowKey, int> flowTable;                       // Flujos aprendidos: (src,dst) -> puerto
    std::set<FlowKey> enConsulta;                           // Flujos que ya consultaron controller
    int packetCounter = 0;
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
    for (int i=0; i<4; i++) forwardedPerPort[i]=0;
    queriesToController = 0;
    consultaIdToFlow.clear();
    bufferPorFlujo.clear();
    flowTable.clear();
    enConsulta.clear();
}

void Switch::handleMessage(cMessage *msg)
{
    if (msg->getArrivalGate()->isName("in")) {
        // Llega desde tranceiver
        Packet *pkt = check_and_cast<Packet *>(msg);
        int src = pkt->getSrc();
        int dst = pkt->getDst();
        FlowKey key(src, dst);

        if (flowTable.count(key) > 0) {
            // Flujo ya conocido
            int outPort = flowTable[key];
            send(pkt, "out", outPort);
            if (outPort >=0 && outPort<4) forwardedPerPort[outPort]++;
        } else {
            // No conocido: ¿ya en consulta?
            bufferPorFlujo[key].push_back(pkt); // Bufferiza SIEMPRE este paquete
            if (enConsulta.count(key) == 0) {
                // Lanza consulta por header solo UNA vez
                Packet *headerCopy = new Packet("headerQuery");
                headerCopy->setSrc(src);
                headerCopy->setDst(dst);
                headerCopy->setPayload("HEADER_QUERY");
                packetCounter++;
                headerCopy->setKind(packetCounter);
                send(headerCopy, "outController");
                consultaIdToFlow[packetCounter] = key;
                enConsulta.insert(key);
                queriesToController++;
            }
            // Si ya en consulta, solo bufferiza y espera respuesta
        }
    }
    else if (msg->getArrivalGate()->isName("inController")) {
        // Llega respuesta del controller
        Packet *response = check_and_cast<Packet *>(msg);
        int packetId = response->getKind();
        int outPort = response->getDst();

        // Obtén el flujo correspondiente a esa consulta
        FlowKey key = consultaIdToFlow[packetId];
        flowTable[key] = outPort;
        enConsulta.erase(key);
        consultaIdToFlow.erase(packetId);

        // Reenvía TODOS los paquetes en buffer del flujo
        auto& buffer = bufferPorFlujo[key];
        for (Packet* p : buffer) {
            send(p, "out", outPort);
            if (outPort>=0 && outPort<4) forwardedPerPort[outPort]++;
        }
        buffer.clear();
    }
}

void Switch::finish()
{
    EV << "=== Switch Summary ===\n";
    EV << "Queries to controller: " << queriesToController << "\n";
    for (int i=0; i<4; i++)
        EV << "Forwarded to port " << i << ": " << forwardedPerPort[i] << "\n";
    // Limpieza de todos los buffers de paquetes no entregados (raro pero seguro)
    for (auto &kv : bufferPorFlujo) {
        for (Packet* p : kv.second) delete p;
    }
    bufferPorFlujo.clear();
    consultaIdToFlow.clear();
    flowTable.clear();
    enConsulta.clear();
}
