#include "mainwindow.h"
#include "./ui_mainwindow.h"



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //标题修改
    setWindowTitle("服务器");

    //状态栏的连接状态：
    vis=false;
    m_status=new QLabel("false",this);

    //label中的默认端口值
    ui->port->setText("9999");

    //创建监听的服务器对象
    m_s=new QTcpServer(this);

    //当有新的连接时
    connect(m_s,&QTcpServer::newConnection,this,[=](){
        //得到和客户端建立连接之后用于通信的QTcpSocket套接字对象
        m_t=m_s->nextPendingConnection();

        //将按钮设为不可用状态
        ui->setListen->setDisabled(true);

        //状态栏的连接状态更改
        m_status->setText("true");
        vis=true;

        //当可以接受数据时
        connect(m_t,&QTcpSocket::readyRead,this,[=](){
            //读到所有的数据
            QByteArray data=m_t->readAll();

            //将数据发送到多行输入框
            ui->record->append("客户端say"+data);
        });

        //当客户端连接断开时
        connect(m_t,&QTcpSocket::disconnected,this,[=](){
            //关闭
            m_t->close();

            //删除
            m_t->deleteLater();

            //状态栏的连接状态更改
            vis=false;
            m_status->setText("false");

            //将按钮设为可用状态
            ui->setListen->setDisabled(false);
        });
    });




    //状态栏
    ui->statusbar->addWidget(new QLabel("连接状态："));
    ui->statusbar->addWidget(m_status);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_setListen_clicked()
{
    bool ok=false;

    //读取label中输入的端口号
    unsigned short port=ui->port->text().toUShort(&ok);

    if(ok==false){
        ui->record->append("端口号错误，转换失败");
        return;
    }

    ui->record->append("已开启监听");

    //打开监听
    bool lis=m_s->listen(QHostAddress::Any,port);

    //监听失败
    if(lis==false){
        ui->record->append("监听失败");
    }
}


void MainWindow::on_sendMsg_clicked()
{
    //还没有连接成功，直接返回
    if(vis==false){
        ui->record->append("还没连接客户端");
        return;
    }


    //得到多行输入框内的文本
    QString msg=ui->meg->toPlainText();

    //清空多行输入框
    ui->meg->clear();

    //发送给客户端
    m_t->write(msg.toUtf8());

    //将数据发送到多行输入框
    ui->record->append("服务器say"+msg);
}

