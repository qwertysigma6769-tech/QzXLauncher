#pragma once

#include "launch/LaunchStep.h"
#include "net/NetJob.h"

/**
 * Makes sure authlib-injector.jar (needed by Ely.by accounts) exists in the launcher data folder,
 * downloading it if necessary.
 */
class EnsureAuthlibInjector : public LaunchStep {
    Q_OBJECT

   public:
    explicit EnsureAuthlibInjector(LaunchTask* parent);
    ~EnsureAuthlibInjector() override = default;

    void executeTask() override;
    bool canAbort() const override { return true; }
    bool abort() override;

    static QString jarPath();

   private:
    NetJob::Ptr m_task;
};
