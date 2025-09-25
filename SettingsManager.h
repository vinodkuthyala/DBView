#ifndef SETTINGSMANAGER_H
#define SETTINGSMANAGER_H

#include <QString>
#include <QtXml\QDomDocument>
#include <QtXml\QDomElement>
#include <QtXml\QDomNode>
#include <QtXml\QDomText>
#include <QTextStream>

struct DbConfig {
    QString host ="localhost";
    int port = 5432;
    QString dbname ="postgres";
    QString user = "postgres";
};

class SettingsManager
{
public:
    explicit SettingsManager();
    ~SettingsManager()
    {
        QDomNodeList lst = doc->childNodes();
        doc->clear();
        delete doc;
    }

    void save(const DbConfig& cfg);
    DbConfig load();

private:
    QString m_filePath = "C:\\ProgramData\\DbManager\\settings.xml";
    QDomDocument*  doc = new QDomDocument("settings");
    
};

#endif // SETTINGSMANAGER_H
