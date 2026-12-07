#ifndef BASICITEMMANAGER_H
#define BASICITEMMANAGER_H
#include "abstractitemmanager.h"
#include "simplegrconnection.h"
#include "staticgritem.h"
#include <QStringView>
#include <functional>

class BasicItemManager:public QObject, public AbstractItemManager
{
    Q_OBJECT
private:
    QMap<uint,AbstractGrQtItem*>                        _items_;
    QMap<uint,AbstractGrQtConnection*>                  _connections_;
    QString                                             _last_error_;
    QMap<QString,std::function<void(unsigned int)>>     _callbacks_;
    bool checkItemType(char gr_type) const;
    bool checkConnectionType(char gr_type) const;
public:
    BasicItemManager();
    virtual ~BasicItemManager();
    virtual AbstractGrItem* createItem(qreal x_coord, qreal y_coord, qreal z_coord, char type, uint id = 0) override;
    virtual bool deleteItem(AbstractGrItem* item) override;
    virtual bool deleteItem(uint id) override;
    virtual AbstractGrItem* findItem(uint id) const override;
    virtual AbstractGrItem* findItem(qreal x_coord, qreal y_coord) override;
    virtual AbstractGrConnection* createConnection(AbstractGrItem* source,
                                                   AbstractGrItem* destination,
                                                   char type,
                                                   uint id = 0) override;
    virtual bool deleteConnection(AbstractGrConnection* connection) override;
    virtual bool deleteConnection(uint id) override;
    virtual AbstractGrConnection* findConnection(uint id) const override;
    virtual AbstractGrConnection* findConnection(AbstractGrItem* source,
                                                 AbstractGrItem* destination) override;

    virtual QStringView getLastError() const override;
    void addCallbackFunc(const QString& model_name, std::function<void(unsigned int)> callback_func);
    void removeCallbackFunc(const QString& model_name);
signals:
    void objectUpdated(uint id);
    void objectRemoved(uint id);
};

#endif // BASICITEMMANAGER_H
