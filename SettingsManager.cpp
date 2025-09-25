#include "SettingsManager.h"
#include <QFile>



SettingsManager::SettingsManager()
{

    DbConfig cfg;

    
    QDomElement root = doc->createElement("settings");
    doc->appendChild(root);

    QDomElement db = doc->createElement("database");
    root.appendChild(db);


    //QDomElement eHost = doc.createElement("host");
    //eHost.appendChild(doc.createTextNode(cfg.host));
    //db.appendChild(eHost);

    //QDomElement ePort = doc.createElement("port");
    //ePort.appendChild(doc.createTextNode(QString::number(cfg.port)));
    //db.appendChild(ePort);

    //QDomElement eDb = doc.createElement("dbname");
    //eDb.appendChild(doc.createTextNode(cfg.dbname));
    //db.appendChild(eDb);

    //QDomElement eUser = doc.createElement("user");
    //eUser.appendChild(doc.createTextNode(cfg.user));
    //db.appendChild(eUser);

    QFile outFile(m_filePath);

    //Check if the file exists
    if (!outFile.exists()) {
         //Try to create and open the file for writing
        if (outFile.open(QIODevice::WriteOnly)) {
            QTextStream out(&outFile);
            doc->save(out, 4);  //Write the XML content
            outFile.close();
        }

    }

}

void SettingsManager::save(const DbConfig& cfg)
{

}

DbConfig SettingsManager::load()
{
    DbConfig cfg;
    QFile file(m_filePath);
    if (!file.open(QIODevice::ReadOnly))
        return cfg; // return defaults if not found

    QDomDocument doc;
    if (!doc.setContent(&file)) {
        file.close();
        return cfg;
    }
    file.close();

    QDomElement root = doc.documentElement();
    QDomElement db = root.firstChildElement("database");

    cfg.host = db.firstChildElement("host").text();
    cfg.port = db.firstChildElement("port").text().toInt();
    cfg.dbname = db.firstChildElement("dbname").text();
    cfg.user = db.firstChildElement("user").text();

    return cfg;
}
