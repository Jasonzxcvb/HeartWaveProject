#include "history.h"

History::History(const double list[],const QString& name,const QDateTime &time, const double coherence, const double powerLevel, const double length, const int challengeLevel, const int breathPacer)
{
    if (time.isValid())
    {
        //this->dataList = list;
        for (int i = 0; i < sizeof(list) / sizeof(list[0]); i++) {
            dataList[i] = list[i]; // copy list
        }
        this->name = name;
        this->time = time;
        this->coherence = coherence;
        this->powerLevel = powerLevel;
        this->length = length;
        this->challengeLevel = challengeLevel;
        this->breathPacer = breathPacer;
    }
}
QString History::toString(){
    QString returnString =
                name + "\n"
                + time.toString() +"\n"
                + "    Coherence: " +QString::number(coherence) + "\n"
                + "    Power level: " +QString:: number(powerLevel) + "\n"
                + "    Length: " + QString:: number(length) + "\n"
                + "    ChallengeLevel: " + QString:: number(challengeLevel) + "\n"
                + "    BreathPacer: " + QString:: number(breathPacer) + "\n";
    return returnString;
}

//getters
QString History::getName(){return name;}
QDateTime History::getStartTime(){return time;}
double History::getCoherence(){return coherence;}
double History::getPowerLevel(){return powerLevel;}
double History::getLength(){return length;}
int History::getChallengeLevel(){return challengeLevel;}
int History::getBreathPacer(){return breathPacer;}
double* History::getList(){return dataList;}

