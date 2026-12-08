#ifndef GVIEW_TABLEVERTEXMODEL_H
#define GVIEW_TABLEVERTEXMODEL_H
#define INACTIVE_PHANTOM_ROW -1
#define VM_COLUMN_COUNT 1
#include "gviewitem.h"
#include <QIODevice>
#include <QAbstractTableModel>
#include <QMimeData>
#include <QDataStream>
#include <supplement/SuperstructForManagableDataModels.h>
#include <graphic_objects/abstractgrqtitem.h>

typedef QList<vert_map*> nest_vert_map;

class AltVertexModel:public QAbstractTableModel
{
    Q_OBJECT
private:
    QMap<int,AbstractGrQtItem*> _vertices_map_;
    QMap<int,AbstractGrQtItem*> _proxy_map_;
    QMap<uint,int>      _ID_row_dependency_;
    char                _model_flags_;
    int                 _dragged_row_;
    int                 _phantom_row_;

    QMap<int,AbstractGrQtItem*>& getActualMap();
    QVariant getData(int row) const;
    const QMap<int,AbstractGrQtItem*>& getActualCMap() const;
    int getActualSize() const;
    void switchDependencies();              //Выклікаць, калі даведнік зьмяняецца
    bool isRowValid(int row) const;
    bool uploadData(int row, int column, const QVariant& val);
    QVariant downloadData(int row, int column) const;
    QList<AbstractGrQtItem*> convertVertMapToList(const QMap<int,AbstractGrQtItem*>& dict) const;
protected:
    QList<AbstractGrQtItem*> getActiveItemList() const;
    QList<AbstractGrQtItem*> getDefaultITemList() const;
    virtual bool isColumnValid(int column, AbstractGrQtItem * const element) const;     //Дадаць да ітемаў абстрактны метад, вылічаючы колькасьць параметраў

public:
    enum VMODEL_FLAGS{VM_NoFlags = 0x00,
                  VM_Proxy_isActive = 0x01,
                  VM_Sorted = 0x02,
                  VM_Filtered = 0x04};
    AltVertexModel(QObject* tata = nullptr);
    virtual ~AltVertexModel();

    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex& index,int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;
    QStringList mimeTypes() const override;
    QMimeData* mimeData(const QModelIndexList& indexes) const override;
    bool dropMimeData(const QMimeData* data, Qt::DropAction action,
                      int row, int column, const QModelIndex& parent) override;
    Qt::DropActions supportedDropActions() const override;
    Qt::DropActions supportedDragActions() const override;

    bool moveRows(const QModelIndex& sourceParent,
                  int sourceRow, int count, const
                  QModelIndex& destParent, int destChild) override;
    bool insertRows(int row, int count, const QModelIndex& parent) override;
    bool removeRows(int row, int count, const QModelIndex& parent) override;
};

class VertexModel:public QAbstractTableModel, public SuperSFMDM
{
    Q_OBJECT
private:
    //QVector<AbstractGrInterface*> _vertices2_;
    //QMap<int,AbstractGrItem*> _vertices_map_;
    //QMap<uint,int>      _ID_row_dependency_;
    QVector<GViewItem*> _vertices_;
    QVector<GViewItem*> _proxy_vector_;
    char _vm_flags_;
    int _dragged_row_;
    int _phantom_row_;
    bool (*_sort_func_)(GViewItem* left, GViewItem* right);
    int getActualSize() const;
    bool isRowValid(int row) const;
    QVariant getData(int row) const;
    QVector<GViewItem*>* getActualList();
    const QVector<GViewItem*>* getActualCList() const;
    bool loadData(int row, const QVariant& data);
    int getItemNumByID(uint id);
public:
    enum VM_FLAGS{VM_NoFlags = 0x00,
                  VM_Proxy_isActive = 0x01,
                  VM_Sorted = 0x02,
                  VM_Filtered = 0x04};
    VertexModel(QObject * tata = nullptr);
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    QVariant data(const QModelIndex& index,int role = Qt::DisplayRole) const override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;
    QStringList mimeTypes() const override;
    QMimeData* mimeData(const QModelIndexList& indexes) const override;
    bool dropMimeData(const QMimeData* data, Qt::DropAction action,
                      int row, int column, const QModelIndex& parent) override;
    Qt::DropActions supportedDropActions() const override;
    Qt::DropActions supportedDragActions() const override;

    bool moveRows(const QModelIndex& sourceParent,
                  int sourceRow, int count, const
                  QModelIndex& destParent, int destChild) override;
    bool insertRows(int row, int count, const QModelIndex& parent) override;
    bool removeRows(int row, int count, const QModelIndex& parent) override;
    void addItem(GViewItem* item, int row = -1);
    //void addItem(AbstractGrInterface* item, int row = -1);
    void removeItem(GViewItem* item);
    //void removeItem(AbstractGrInterface* item);
    void removeItem(uint ID);
    uint itemID(int row);
    int itemRow(uint id);
    //int itemRow(AbstractGrInterface* item);
    int size();
    GViewItem* operator[](int num);
    GViewItem* at(int num);
    int rowIndex(GViewItem * item) const;
    bool contains(GViewItem* item)const;
    QVector<GViewItem*>::const_iterator begin() const;
    QVector<GViewItem*>::const_iterator end() const;
    QVector<GViewItem*>::const_iterator find(GViewItem* item);
    int extractMimeData(const QMimeData* mimeData) const;
    void setVMFlags(char vm_flags);
    char getVMFlags() const;
    void setPhantomRow(int phantom_row);
    int phantomRow() const;
    void clearPhantomRow();
    void setDraggedRow(int dragged_row);
    void clearDraggedRow();
    void gatherItemInfo(nest_vert_map& vertices) const;

    /*Функцыі надбудовы*/
    virtual void updateFromStructure(uint id, QStringView sender_model) override;
    virtual std::function<void(unsigned int, QStringView)> getCallbackFunction() override;
protected:
    virtual bool sortVM(GViewItem* left, GViewItem* right);
    virtual bool filter(GViewItem* element);
private slots:
    void objectChangedFromInside(GViewItem* item);
public slots:
//!    void objectChanged(uint ID);
//!    void objectRemoved(uint ID);
};


#endif // GVIEW_TABLEVERTEXMODEL_H
