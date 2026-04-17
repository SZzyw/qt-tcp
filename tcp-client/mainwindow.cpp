#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QAbstractSocket>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //标题修改
    setWindowTitle("客户端");

    //将按钮设为可用状态,断开相反
    ui->connect->setDisabled(false);
    ui->disconnect->setDisabled(true);

    //状态栏的连接状态：
    vis=false;
    m_status=new QLabel("false",this);

    //label中的默认端口值
    ui->port->setText("9999");

    //label中的默认ip地址值
    ui->ip->setText("127.0.0.1");

    //创建用于通信的QTcpSocket套接字对象
    m_t=new QTcpSocket(this);


    //当连接成功时
    connect(m_t,&QTcpSocket::connected,this,[=](){
        //将按钮设为不可用状态,断开相反
        ui->connect->setDisabled(true);
        ui->disconnect->setDisabled(false);

        //状态栏的连接状态：
        vis=true;
        m_status->setText("true");
    });

    //当可以接受数据时
    connect(m_t,&QTcpSocket::readyRead,this,[=](){
        //读到所有的数据
        QByteArray data=m_t->readAll();

        //将数据发送到多行输入框
        ui->record->append("服务器say"+data);
    });

    //当客户端连接断开时
    connect(m_t,&QTcpSocket::disconnected,this,[=](){
        //关闭
        m_t->close();

        //将按钮设为可用状态,断开相反
        ui->connect->setDisabled(false);
        ui->disconnect->setDisabled(true);

        //状态栏的连接状态更改
        vis=false;
        m_status->setText("false");
    });

    //连接失败
    connect(m_t,&QTcpSocket::errorOccurred,this,[=](QAbstractSocket::SocketError er){
        ui->record->append("连接错误:"+m_t->errorString());
    });

    //状态栏
    ui->statusbar->addWidget(new QLabel("连接状态："));
    ui->statusbar->addWidget(m_status);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_connect_clicked()
{
    //判断toUShort是否转换成功
    bool ok=false;

    //读取label中输入的端口号
    unsigned short port=ui->port->text().toUShort(&ok);

    if(ok==false){
        ui->record->append("端口号错误，转换失败");
        return;
    }

    //读取label中输入的ip地址
    QString ip=ui->ip->text();

    //连接服务器
    m_t->connectToHost(QHostAddress(ip),port);
}


void MainWindow::on_sendMsg_clicked()
{
    //还没有连接成功，直接返回
    if(vis==false){
        ui->record->append("还没连接客户端");
        return;
    }

    //得到多行输入框内的文本
    QString msg=ui->msg->toPlainText();

    //清空多行输入框
    ui->msg->clear();

    //发送给服务器
    m_t->write(msg.toUtf8());

    //将数据发送到多行输入框
    ui->record->append("客户端say"+msg);
}


void MainWindow::on_disconnect_clicked()
{
    m_t->close();
}

