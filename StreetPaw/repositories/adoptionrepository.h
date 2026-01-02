#ifndef ADOPTIONREPOSITORY_H
#define ADOPTIONREPOSITORY_H

#include "baserepository.h"
#include "adoptionapplication.h"
#include <QList>
#include <optional>

class AdoptionRepository : public BaseRepository
{
public:
    static AdoptionRepository& instance();

    // CRUD
    int create(const AdoptionApplication& application);
    bool update(const AdoptionApplication& application);
    bool remove(int id);
    std::optional<AdoptionApplication> findById(int id);
    QList<AdoptionApplication> findAll();

    // Queries
    QList<AdoptionApplication> findByAnimalId(int animalId);
    QList<AdoptionApplication> findByApplicantId(int applicantId);
    QList<AdoptionApplication> findByStatus(AdoptionApplication::Status status);
    QList<AdoptionApplication> findPending();
    int countByStatus(AdoptionApplication::Status status);
    bool hasActiveApplication(int animalId, int applicantId);

private:
    AdoptionRepository() = default;
    AdoptionApplication mapToApplication(const QSqlQuery& query);
};

#endif // ADOPTIONREPOSITORY_H
