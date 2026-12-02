// shiny-installer — instalador gráfico da ShinyOS (roda no KDE do modo live).
//
// Só faz as perguntas. Quem instala é o "shiny-install --auto" (respostas pela
// entrada padrão, nunca em arquivo), e a lista de discos e opções vem do
// "shiny-install --gui-info". O usuário do live tem sudo sem senha.
#include <QtDBus>
#include <QtWidgets>

static const char *INSTALL = "/usr/sbin/shiny-install";
static const char *LOG_PATH = "/tmp/shiny-install.log";

struct Info {
    QStringList keymapNames, keymapValues, tzNames, tzValues, diskNames, diskValues;
    QString error;

    void load()
    {
        *this = Info();
        QProcess p;
        p.start("sudo", {"-n", INSTALL, "--gui-info"});
        if (!p.waitForFinished(20000) || p.exitCode() != 0) {
            error = QString::fromUtf8(p.readAllStandardError()).trimmed();
            if (error.isEmpty()) error = "Não consegui rodar o shiny-install --gui-info.";
            return;
        }
        for (const QString &line : QString::fromUtf8(p.readAllStandardOutput()).split('\n')) {
            const QStringList f = line.split('\t');
            if (f.size() < 2) continue;
            if (f[0] == "keymap_names") keymapNames = f[1].split('|');
            else if (f[0] == "keymap_values") keymapValues = f[1].split(' ');
            else if (f[0] == "tz_names") tzNames = f[1].split('|');
            else if (f[0] == "tz_values") tzValues = f[1].split(' ');
            else if (f[0] == "disk" && f.size() >= 3) { diskValues << f[1]; diskNames << f[2]; }
        }
    }
};
static Info info;

static QLabel *wrapLabel(const QString &text)
{
    auto *l = new QLabel(text);
    l->setWordWrap(true);
    l->setTextFormat(Qt::RichText);
    return l;
}

static QListWidget *makeList(const QStringList &items)
{
    auto *l = new QListWidget;
    l->addItems(items);
    l->setCurrentRow(items.isEmpty() ? -1 : 0);
    return l;
}

// Layout do console (loadkmap) -> layout do XKB que o KWin usa
static QString xkb(const QString &keymap)
{
    if (keymap == "br-abnt2") return "br";
    if (keymap == "pt-latin1") return "pt";
    if (keymap == "uk") return "gb";
    return keymap.isEmpty() ? "us" : keymap;
}

// --------------------------------------------------------------------------
class WelcomePage : public QWizardPage {
public:
    WelcomePage()
    {
        setTitle("Bem-vindo(a) à ShinyOS!");
        auto *v = new QVBoxLayout(this);
        v->addWidget(wrapLabel(
            "Este assistente instala a ShinyOS no seu computador, com o desktop KDE Plasma que "
            "você está usando agora. Não precisa de internet.<br><br>"
            "<b>Antes de começar:</b><ul>"
            "<li>Faça backup: o disco escolhido será <b>apagado por inteiro</b>.</li>"
            "<li>São uns 10 GB de disco (recomendado: 20 GB ou mais).</li>"
            "<li>A cópia leva alguns minutos.</li></ul>"));
        if (!info.error.isEmpty())
            v->addWidget(wrapLabel("<span style='color:#d43d51'><b>Problema:</b> " +
                                   info.error.toHtmlEscaped() + "</span>"));
        v->addStretch();
    }
    bool isComplete() const override { return info.error.isEmpty(); }
};

class KeyboardPage : public QWizardPage {
public:
    QListWidget *list = makeList(info.keymapNames);

    KeyboardPage()
    {
        setTitle("Teclado");
        setSubTitle("Escolha o layout do seu teclado. Ele já passa a valer agora.");
        auto *v = new QVBoxLayout(this);
        v->addWidget(list);
        v->addWidget(new QLabel("Teste o teclado aqui (ç, acentos, @...):"));
        v->addWidget(new QLineEdit);
        registerField("keymap", list, "currentRow", SIGNAL(currentRowChanged(int)));
        connect(list, &QListWidget::currentRowChanged, this, [](int row) {
            if (row < 0 || row >= info.keymapValues.size()) return;
            // Mesmo que o módulo de teclado do Plasma faz: grava o kxkbrc e avisa o KWin
            QDir().mkpath(QDir::homePath() + "/.config");
            QFile f(QDir::homePath() + "/.config/kxkbrc");
            if (f.open(QIODevice::WriteOnly | QIODevice::Truncate))
                f.write("[Layout]\nLayoutList=" + xkb(info.keymapValues[row]).toUtf8() + "\nUse=true\n");
            f.close();
            QDBusConnection::sessionBus().send(
                QDBusMessage::createSignal("/Layouts", "org.kde.keyboard", "reloadConfig"));
        });
    }
};

class DiskPage : public QWizardPage {
public:
    QListWidget *list = new QListWidget;
    QLabel *warn = wrapLabel("");

    DiskPage()
    {
        setTitle("Onde instalar?");
        setSubTitle("Escolha o disco onde a ShinyOS vai ficar.");
        auto *v = new QVBoxLayout(this);
        v->addWidget(list);
        v->addWidget(warn);
        auto *refresh = new QPushButton(QIcon::fromTheme("view-refresh"), "Atualizar a lista");
        auto *h = new QHBoxLayout;
        h->addWidget(refresh);
        h->addStretch();
        v->addLayout(h);
        registerField("disk", list, "currentRow", SIGNAL(currentRowChanged(int)));
        connect(list, &QListWidget::currentRowChanged, this, [this] { update(); });
        connect(refresh, &QPushButton::clicked, this, [this] { info.load(); fill(); });
        fill();
    }
    void fill()
    {
        list->clear();
        list->addItems(info.diskNames);
        list->setCurrentRow(info.diskNames.isEmpty() ? -1 : 0);
        update();
    }
    void update()
    {
        int r = list->currentRow();
        warn->setText(r < 0 ? "<span style='color:#d43d51'><b>Nenhum disco com pelo menos 1 GB foi "
                              "encontrado.</b> Conecte um disco e clique em Atualizar.</span>"
                            : "<span style='color:#d43d51'><b>Tudo em /dev/" + info.diskValues[r] +
                                  " será apagado:</b> arquivos, partições e outros sistemas.</span>");
        emit completeChanged();
    }
    bool isComplete() const override { return list->currentRow() >= 0; }
};

class UserPage : public QWizardPage {
public:
    QLineEdit *user = new QLineEdit, *pass1 = new QLineEdit, *pass2 = new QLineEdit;
    QLineEdit *rpass1 = new QLineEdit, *rpass2 = new QLineEdit;
    QCheckBox *same = new QCheckBox("Usar a mesma senha para o administrador (root)");
    QLabel *err = wrapLabel("");

    UserPage()
    {
        setTitle("Seu usuário");
        setSubTitle("É com ele que você entra na ShinyOS. Ele é administrador e pode usar o sudo.");
        user->setValidator(new QRegularExpressionValidator(QRegularExpression("[a-z_][a-z0-9_-]{0,31}"), user));
        user->setPlaceholderText("letras minúsculas, sem espaços");
        for (QLineEdit *e : {pass1, pass2, rpass1, rpass2}) e->setEchoMode(QLineEdit::Password);
        same->setChecked(true);
        auto *g = new QFormLayout(this);
        g->addRow("Nome de usuário:", user);
        g->addRow("Senha:", pass1);
        g->addRow("Repita a senha:", pass2);
        g->addRow(same);
        g->addRow("Senha do root:", rpass1);
        g->addRow("Repita a senha do root:", rpass2);
        g->addRow(err);
        auto toggle = [this, g] {
            g->setRowVisible(rpass1, !same->isChecked());
            g->setRowVisible(rpass2, !same->isChecked());
        };
        connect(same, &QCheckBox::toggled, this, toggle);
        toggle();
        registerField("user*", user);
        registerField("pass", pass1);
        registerField("rootpass", rpass1);
        registerField("sameroot", same);
    }
    bool validatePage() override
    {
        QString u = user->text(), e;
        static const QStringList reserved = {"root", "daemon", "nobody", "live", "messagebus"};
        if (reserved.contains(u) || u.startsWith("nixbld")) e = "O nome \"" + u + "\" é reservado. Escolha outro.";
        else if (pass1->text().isEmpty()) e = "Escolha uma senha.";
        else if (pass1->text() != pass2->text()) e = "As senhas não conferem.";
        else if (!same->isChecked() && rpass1->text().isEmpty()) e = "Escolha uma senha para o root.";
        else if (!same->isChecked() && rpass1->text() != rpass2->text()) e = "As senhas do root não conferem.";
        err->setText(e.isEmpty() ? "" : "<span style='color:#d43d51'><b>" + e.toHtmlEscaped() + "</b></span>");
        return e.isEmpty();
    }
};

class ComputerPage : public QWizardPage {
public:
    QLineEdit *host = new QLineEdit("shinyos");
    QListWidget *tz = makeList(info.tzNames);

    ComputerPage()
    {
        setTitle("Este computador");
        setSubTitle("Nome na rede e fuso horário.");
        host->setValidator(new QRegularExpressionValidator(QRegularExpression("[A-Za-z0-9][A-Za-z0-9-]{0,62}"), host));
        auto *v = new QVBoxLayout(this);
        v->addWidget(new QLabel("Nome do computador:"));
        v->addWidget(host);
        v->addSpacing(8);
        v->addWidget(new QLabel("Fuso horário:"));
        v->addWidget(tz);
        // não é campo obrigatório ("host*"): o QWizard só aceitaria se mudasse do padrão
        registerField("host", host);
        connect(host, &QLineEdit::textChanged, this, &QWizardPage::completeChanged);
        registerField("tz", tz, "currentRow", SIGNAL(currentRowChanged(int)));
    }
    bool isComplete() const override { return host->hasAcceptableInput(); }
};

class SummaryPage : public QWizardPage {
public:
    QLabel *summary = wrapLabel("");
    QCheckBox *confirm = new QCheckBox;

    SummaryPage()
    {
        setTitle("Tudo pronto?");
        setSubTitle("Confira as escolhas. Para mudar algo, use Voltar.");
        setCommitPage(true);
        setButtonText(QWizard::CommitButton, "Instalar");
        auto *v = new QVBoxLayout(this);
        v->addWidget(summary);
        v->addStretch();
        v->addWidget(confirm);
        registerField("confirm*", confirm);
    }
    void initializePage() override
    {
        auto row = [](const QString &k, const QString &v) {
            return "<tr><td style='padding:3px 24px 3px 0; color:gray'>" + k + "</td><td><b>" +
                   v.toHtmlEscaped() + "</b></td></tr>";
        };
        int d = field("disk").toInt(), k = field("keymap").toInt(), t = field("tz").toInt();
        summary->setText("<table>" + row("Disco", info.diskNames.value(d)) + row("Usuário", field("user").toString()) +
                         row("Computador", field("host").toString()) + row("Teclado", info.keymapNames.value(k)) +
                         row("Fuso horário", info.tzNames.value(t)) + row("Desktop", "KDE Plasma (copiado do live)") +
                         row("Boot", QFile::exists("/usr/lib/shinyos/bios/core.img") ? "UEFI e BIOS" : "UEFI") +
                         "</table>");
        confirm->setText("Entendo que tudo em /dev/" + info.diskValues.value(d) + " será apagado");
        confirm->setChecked(false);
    }
};

class InstallPage : public QWizardPage {
public:
    QProgressBar *bar = new QProgressBar;
    QLabel *step = new QLabel, *detail = new QLabel, *clock = new QLabel;
    QListWidget *log = new QListWidget;
    QProcess proc;
    QFile logFile{LOG_PATH};
    QElapsedTimer elapsed;
    QTimer tick;
    QByteArray pending;
    bool done = false, ok = false;

    InstallPage()
    {
        setTitle("Instalando a ShinyOS");
        setSubTitle("Isso leva alguns minutos. Não desligue o computador.");
        setFinalPage(true);
        bar->setRange(0, 600);
        step->setStyleSheet("font-weight: bold");
        detail->setTextInteractionFlags(Qt::TextSelectableByMouse);
        detail->setMinimumWidth(100);
        auto *h = new QHBoxLayout;
        h->addWidget(step, 1);
        h->addWidget(clock);
        auto *v = new QVBoxLayout(this);
        v->addWidget(bar);
        v->addLayout(h);
        v->addWidget(detail);
        v->addWidget(log);
        proc.setProcessChannelMode(QProcess::MergedChannels);
        connect(&proc, &QProcess::readyRead, this, [this] { readOutput(); });
        connect(&proc, &QProcess::finished, this, [this](int code, QProcess::ExitStatus st) { finish(st == QProcess::NormalExit && code == 0); });
        connect(&proc, &QProcess::errorOccurred, this, [this](QProcess::ProcessError e) {
            if (e == QProcess::FailedToStart) { line("WARN Não consegui iniciar o sudo/shiny-install."); finish(false); }
        });
        connect(&tick, &QTimer::timeout, this, [this] {
            qint64 s = elapsed.elapsed() / 1000;
            clock->setText(QString("%1:%2").arg(s / 60).arg(s % 60, 2, 10, QChar('0')));
        });
    }

    static QByteArray quote(const QString &s)
    {
        return "'" + s.toUtf8().replace("'", "'\\''") + "'";
    }

    void initializePage() override
    {
        int d = field("disk").toInt();
        bool same = field("sameroot").toBool();
        QByteArray answers;
        auto put = [&](const char *k, const QString &v) { answers += QByteArray(k) + "=" + quote(v) + "\n"; };
        put("disk", info.diskValues.value(d));
        put("user_new", field("user").toString());
        put("user_pass", field("pass").toString());
        put("root_pass", same ? field("pass").toString() : field("rootpass").toString());
        put("hostname_new", field("host").toString());
        put("keymap_new", info.keymapValues.value(field("keymap").toInt()));
        put("tz_new", info.tzValues.value(field("tz").toInt()));
        put("install_nix", "1");
        put("install_desktop", "1");
        // as senhas não ficam guardadas nos campos depois daqui
        for (const char *f : {"pass", "rootpass"}) setField(f, QString());

        if (!logFile.open(QIODevice::WriteOnly | QIODevice::Truncate))
            qWarning("sem registro em %s", LOG_PATH);
        step->setText("Começando...");
        elapsed.start();
        tick.start(1000);
        wizard()->button(QWizard::CancelButton)->setEnabled(false);
        proc.start("sudo", {"-n", INSTALL, "--auto"});
        proc.write(answers);
        proc.closeWriteChannel();
        answers.fill(0);
    }

    void readOutput()
    {
        pending += proc.readAll();
        int i;
        while ((i = pending.indexOf('\n')) >= 0) {
            line(QString::fromUtf8(pending.left(i)).trimmed());
            pending.remove(0, i + 1);
        }
    }

    void line(const QString &l)
    {
        if (l.isEmpty()) return;
        logFile.write(l.toUtf8() + "\n");
        logFile.flush();
        static const QRegularExpression re("^STEP (\\d+)/(\\d+) (.*)$");
        auto m = re.match(l);
        if (m.hasMatch()) {
            int n = m.captured(1).toInt(), t = qMax(1, m.captured(2).toInt());
            bar->setValue(600 * (2 * n - 1) / (2 * t));   // meio do passo atual
            step->setText(QString("Passo %1 de %2: %3").arg(n).arg(t).arg(m.captured(3)));
            detail->clear();
        } else if (l.startsWith("OK ")) {
            log->addItem(new QListWidgetItem(QIcon::fromTheme("dialog-ok"), l.mid(3)));
            log->scrollToBottom();
        } else if (l.startsWith("WARN ")) {
            log->addItem(new QListWidgetItem(QIcon::fromTheme("dialog-warning"), l.mid(5)));
            log->scrollToBottom();
        } else if (!l.startsWith("INFO ")) {
            detail->setText(detail->fontMetrics().elidedText(l, Qt::ElideMiddle, detail->width()));
        }
    }

    void finish(bool success)
    {
        if (done) return;
        readOutput();
        done = true;
        ok = success;
        tick.stop();
        logFile.close();
        wizard()->button(QWizard::CancelButton)->setEnabled(true);
        if (ok) {
            bar->setValue(600);
            setTitle("A ShinyOS foi instalada! ✦");
            setSubTitle("Tudo certo.");
            step->setText("Pronto! Tire o pendrive (ou o CD) e reinicie o computador.");
            detail->setText("Depois, entre com o usuário " + field("user").toString() + ".");
            wizard()->setOption(QWizard::HaveCustomButton1, true);
        } else {
            setTitle("A instalação não terminou");
            setSubTitle("Veja o motivo abaixo.");
            step->setText("<span style='color:#d43d51'>Algo deu errado.</span>");
            detail->setText(QString("O registro completo está em %1. Feche e abra o instalador para tentar de novo.").arg(LOG_PATH));
        }
        emit completeChanged();
    }
    bool isComplete() const override { return done; }
};

// Faixa lateral com o ✦ da ShinyOS (aparece na primeira e na última página)
static QPixmap watermark()
{
    QPixmap pm(170, 380);
    QPainter p(&pm);
    QLinearGradient g(0, 0, 170, 380);
    g.setColorAt(0, QColor("#1b0d30"));
    g.setColorAt(1, QColor("#5b2a80"));
    p.fillRect(pm.rect(), g);
    p.setRenderHint(QPainter::Antialiasing);
    QFont f = p.font();
    f.setPointSize(44);
    p.setFont(f);
    p.setPen(QColor("#ff8ad8"));
    p.drawText(QRect(0, 110, 170, 90), Qt::AlignCenter, "✦");
    f.setPointSize(16);
    f.setBold(true);
    p.setFont(f);
    p.setPen(Qt::white);
    p.drawText(QRect(0, 200, 170, 40), Qt::AlignCenter, "ShinyOS");
    return pm;
}

class Wizard : public QWizard {
public:
    InstallPage *install = new InstallPage;

    Wizard()
    {
        setWindowTitle("Instalar a ShinyOS");
        setWindowIcon(QIcon::fromTheme("system-software-install"));
        setWizardStyle(QWizard::ModernStyle);
        setPixmap(QWizard::WatermarkPixmap, watermark());
        setOption(QWizard::NoBackButtonOnLastPage);
        setButtonText(QWizard::BackButton, "Voltar");
        setButtonText(QWizard::NextButton, "Próximo");
        setButtonText(QWizard::CancelButton, "Cancelar");
        setButtonText(QWizard::FinishButton, "Concluir");
        setButtonText(QWizard::CustomButton1, "Reiniciar agora");
        addPage(new WelcomePage);
        addPage(new KeyboardPage);
        addPage(new DiskPage);
        addPage(new UserPage);
        addPage(new ComputerPage);
        addPage(new SummaryPage);
        addPage(install);
        connect(this, &QWizard::customButtonClicked, this, [] {
            QProcess::startDetached("sudo", {"-n", "reboot"});
        });
        resize(820, 540);
    }
    void reject() override
    {
        if (install->proc.state() != QProcess::NotRunning) return;   // não fecha no meio da cópia
        QWizard::reject();
    }
};

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    app.setDesktopFileName("shiny-installer");
    if (!QFile::exists("/etc/shinyos/live")) {
        QMessageBox::information(nullptr, "Instalar a ShinyOS", "O instalador só roda a partir da ShinyOS Live.");
        return 1;
    }
    info.load();
    Wizard w;
    w.show();
    return app.exec();
}
