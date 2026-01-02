#ifndef ADOPTIONCONTROLLER_H
#define ADOPTIONCONTROLLER_H

#include <QObject>
#include <QList>
#include "adoptionapplication.h"

class AdoptionRepository;

class AdoptionController : public QObject
{
    Q_OBJECT

public:
    explicit AdoptionController(QObject *parent = nullptr);
    ~AdoptionController() = default;

    // CRUD Operations
    int createApplication(const AdoptionApplication& application);
    bool updateApplication(const AdoptionApplication& application);
    bool removeApplication(int id);

    // Query Operations
    QList<AdoptionApplication> getAllApplications();
    QList<AdoptionApplication> getPendingApplications();
    QList<AdoptionApplication> getApplicationsByAnimal(int animalId);
    QList<AdoptionApplication> getApplicationsByApplicant(int applicantId);
    std::optional<AdoptionApplication> getApplicationById(int id);

    // Workflow Operations
    bool approveApplication(int appId, int reviewerId, const QString& notes = "");
    bool rejectApplication(int appId, int reviewerId, const QString& notes = "");
    bool withdrawApplication(int appId);

signals:
    void applicationCreated(int appId);
    void applicationUpdated(int appId);
    void applicationApproved(int appId);
    void applicationRejected(int appId);
    void dataChanged();

private:

};

#endif // ADOPTIONCONTROLLER_H
