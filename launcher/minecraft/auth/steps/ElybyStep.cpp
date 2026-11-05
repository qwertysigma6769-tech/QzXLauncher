#include "ElybyStep.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>
#include <QUuid>

#include "Application.h"
#include "Logging.h"
#include "net/NetUtils.h"
#include "net/RawHeaderProxy.h"
#include "net/Upload.h"

ElybyStep::ElybyStep(AccountData* data, bool refresh, QString username, QString password)
    : AuthStep(data), m_refresh(refresh), m_username(std::move(username)), m_password(std::move(password))
{}

QString ElybyStep::describe()
{
    return m_refresh ? tr("Refreshing the Ely.by session") : tr("Logging in to Ely.by");
}

void ElybyStep::perform()
{
    // the client token identifies this launcher installation for the account
    m_clientToken = m_data->yggdrasilToken.refresh_token;
    if (m_clientToken.isEmpty()) {
        m_clientToken = QUuid::createUuid().toString(QUuid::Id128);
    }

    QUrl url;
    QJsonObject body;
    if (m_refresh) {
        if (m_data->yggdrasilToken.token.isEmpty()) {
            emit finished(AccountTaskState::STATE_FAILED_HARD, tr("The Ely.by session has expired, please log in again."));
            return;
        }
        url = QUrl("https://authserver.ely.by/auth/refresh");
        body["accessToken"] = m_data->yggdrasilToken.token;
        body["clientToken"] = m_clientToken;
        body["requestUser"] = false;
    } else {
        url = QUrl("https://authserver.ely.by/auth/authenticate");
        body["username"] = m_username;
        body["password"] = m_password;
        body["clientToken"] = m_clientToken;
        body["requestUser"] = false;
    }

    auto headers = QList<Net::HeaderPair>{
        { "Content-Type", "application/json" },
        { "Accept", "application/json" },
    };

    auto [request, response] = Net::Upload::makeByteArray(url, QJsonDocument(body).toJson(QJsonDocument::Compact));
    m_request = request;
    m_request->addHeaderProxy(std::make_unique<Net::RawHeaderProxy>(headers));
    m_request->enableAutoRetry(false);

    m_task.reset(new NetJob("ElybyStep", APPLICATION->network()));
    m_task->setAskRetry(false);
    m_task->addNetAction(m_request);

    connect(m_task.get(), &Task::finished, this, [this, response] { onRequestDone(response); });

    m_task->start();
    qDebug() << "Contacting Ely.by...";
}

void ElybyStep::onRequestDone(QByteArray* response)
{
    qCDebug(authCredentials()) << *response;
    const auto object = QJsonDocument::fromJson(*response).object();

    if (m_request->error() != QNetworkReply::NoError) {
        qWarning() << "Ely.by reply error:" << m_request->error();
        QString message = object.value("errorMessage").toString();
        if (message.isEmpty()) {
            message = m_request->errorString();
        }
        if (message.contains("two factor", Qt::CaseInsensitive)) {
            message += tr("\nThis account uses two-factor authentication: enter the password as \"password:code\".");
        }

        if (Net::isApplicationError(m_request->error()) && !Net::isServerError(m_request->error())) {
            // wrong credentials / expired token
            emit finished(m_refresh ? AccountTaskState::STATE_FAILED_HARD : AccountTaskState::STATE_FAILED_SOFT,
                          tr("Ely.by: %1").arg(message));
        } else {
            m_data->networkError = m_request->error();
            emit finished(AccountTaskState::STATE_OFFLINE, tr("Failed to contact Ely.by: %1").arg(message));
        }
        return;
    }

    const auto accessToken = object.value("accessToken").toString();
    if (accessToken.isEmpty()) {
        emit finished(AccountTaskState::STATE_FAILED_SOFT, tr("Ely.by returned an invalid response."));
        return;
    }

    auto& token = m_data->yggdrasilToken;
    token.token = accessToken;
    token.refresh_token = object.value("clientToken").toString(m_clientToken);
    token.issueInstant = QDateTime::currentDateTimeUtc();
    token.notAfter = QDateTime();  // unknown, the launcher assumes 24 hours
    token.validity = Validity::Certain;
    token.persistent = true;

    if (!m_refresh) {
        const auto profile = object.value("selectedProfile").toObject();
        const auto id = profile.value("id").toString();
        const auto name = profile.value("name").toString();
        if (id.isEmpty() || name.isEmpty()) {
            emit finished(AccountTaskState::STATE_FAILED_SOFT, tr("This Ely.by account has no game profile (nickname)."));
            return;
        }
        m_data->minecraftProfile.id = id;
        m_data->minecraftProfile.name = name;
        m_data->minecraftProfile.validity = Validity::Certain;
    }

    emit finished(AccountTaskState::STATE_WORKING, tr("Got the Ely.by access token"));
}
