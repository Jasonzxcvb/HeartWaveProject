#ifndef HISTORY_H
#define HISTORY_H

#include <QString>
#include <QDateTime>
#include <QTime>
#include <QPixmap>

//store history for each session, show history on the sreen view list

class History {

    public:
        History(const double list[],const QString& name,const QDateTime& time, const double coherence, const double powerLevel, const double length, const int challengeLevel, const int breathPacer);
        QString toString();
        QString getName();
        QDateTime getStartTime();
        double getCoherence();
        double getPowerLevel();
        double getLength(); 
        int getChallengeLevel();
        int getBreathPacer(); 
        double* getList();

        
    private:
        QString name;
        QDateTime time;
        double coherence;
        double powerLevel;
        double length; 
        int challengeLevel;
        int breathPacer; 
        double dataList[200];
};
#endif
