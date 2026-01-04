#ifndef ADOPTIONCONTROLLER_H
#define ADOPTIONCONTROLLER_H

#include "adoptionapplication.h"
#include <QList>
#include <QObject>

class AdoptionRepository;

/**
 * @brief Controller for handling adoption workflows.
 *
 * Manages the lifecycle of adoption applications and coordinates between
 * views and the repository.
 */
class AdoptionController : public QObject {
  Q_OBJECT

public:
  /**
   * @brief Constructs the AdoptionController.
   * @param parent The parent QObject (optional).
   */
  explicit AdoptionController(QObject *parent = nullptr);
  ~AdoptionController() = default;

  // CRUD Operations
  /**
   * @brief Creates a new adoption application.
   * @param application The application details.
   * @return The ID of the created application.
   */
  int createApplication(const AdoptionApplication &application);
  bool updateApplication(const AdoptionApplication &application);
  bool removeApplication(int id);

  // Query Operations
  /**
   * @brief Retrieves all adoption applications.
   * @return A list of all applications.
   */
  QList<AdoptionApplication> getAllApplications();
  QList<AdoptionApplication> getPendingApplications();
  QList<AdoptionApplication> getApplicationsByAnimal(int animalId);
  QList<AdoptionApplication> getApplicationsByApplicant(int applicantId);
  std::optional<AdoptionApplication> getApplicationById(int id);

  // Workflow Operations
  /**
   * @brief Approves an adoption application.
   * @param appId The application ID.
   * @param reviewerId The ID of the reviewer approving it.
   * @param notes Optional notes.
   * @return True if successful.
   */
  bool approveApplication(int appId, int reviewerId, const QString &notes = "");
  bool rejectApplication(int appId, int reviewerId, const QString &notes = "");
  bool withdrawApplication(int appId);

signals:
  /**
   * @brief Emitted when a new application is created.
   * @param appId The ID of the new application.
   */
  void applicationCreated(int appId);
  void applicationUpdated(int appId);
  void applicationApproved(int appId);
  void applicationRejected(int appId);
  void dataChanged();

private:
};

#endif // ADOPTIONCONTROLLER_H
