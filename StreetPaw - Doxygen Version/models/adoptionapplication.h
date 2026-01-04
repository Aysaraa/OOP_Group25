#ifndef ADOPTIONAPPLICATION_H
#define ADOPTIONAPPLICATION_H

#include <QDateTime>
#include <QString>

/**
 * @brief Represents an adoption application submitted by a user.
 *
 * Stores details about the applicant, their experience, home environment,
 * and the status of the application regarding a specific animal.
 */
class AdoptionApplication {
public:
  /**
   * @brief Status of the adoption application.
   */
  enum class Status {
    Pending,     ///< Application submitted and waiting for review.
    UnderReview, ///< Application is currently being reviewed.
    Approved,    ///< Application has been approved.
    Rejected,    ///< Application has been rejected.
    Withdrawn    ///< Application was withdrawn by the applicant.
  };

  /** @brief Default constructor. */
  AdoptionApplication();
  /**
   * @brief Constructs an application with specific IDs.
   * @param id The application ID.
   * @param animalId The ID of the animal being applied for.
   * @param applicantId The ID of the user applying.
   */
  AdoptionApplication(int id, int animalId, int applicantId);

  // Getters
  int getId() const { return m_id; }
  int getAnimalId() const { return m_animalId; }
  int getApplicantId() const { return m_applicantId; }
  int getReviewedBy() const { return m_reviewedBy; }
  QString getApplicantName() const { return m_applicantName; }
  QString getApplicantPhone() const { return m_applicantPhone; }
  QString getApplicantAddress() const { return m_applicantAddress; }
  QString getHomeType() const { return m_homeType; }
  QString getExperience() const { return m_experience; }
  QString getApplicationText() const { return m_applicationText; }
  QString getApplicantInfo() const { return m_applicantInfo; }
  QString getHomeEnvironment() const { return m_homeEnvironment; }
  QString getExperienceWithPets() const { return m_experienceWithPets; }
  QString getReasonForAdoption() const { return m_reasonForAdoption; }
  Status getStatus() const { return m_status; }
  QString getStatusString() const;
  QString getAdminNotes() const { return m_adminNotes; }
  QString getRejectionReason() const { return m_rejectionReason; }
  QDateTime getAppliedAt() const { return m_appliedAt; }
  QDateTime getReviewedAt() const { return m_reviewedAt; }
  QDateTime getCreatedAt() const { return m_createdAt; }

  // Setters
  void setId(int id) { m_id = id; }
  void setAnimalId(int id) { m_animalId = id; }
  void setApplicantId(int id) { m_applicantId = id; }
  void setReviewedBy(int id) { m_reviewedBy = id; }
  void setApplicantName(const QString &name) { m_applicantName = name; }
  void setApplicantPhone(const QString &phone) { m_applicantPhone = phone; }
  void setApplicantAddress(const QString &addr) { m_applicantAddress = addr; }
  void setHomeType(const QString &type) { m_homeType = type; }
  void setExperience(const QString &exp) { m_experience = exp; }
  void setApplicationText(const QString &text) { m_applicationText = text; }
  void setApplicantInfo(const QString &info) { m_applicantInfo = info; }
  void setHomeEnvironment(const QString &env) { m_homeEnvironment = env; }
  void setExperienceWithPets(const QString &exp) { m_experienceWithPets = exp; }
  void setReasonForAdoption(const QString &reason) {
    m_reasonForAdoption = reason;
  }
  void setStatus(Status status) { m_status = status; }
  void setAdminNotes(const QString &notes) { m_adminNotes = notes; }
  void setRejectionReason(const QString &reason) { m_rejectionReason = reason; }
  void setAppliedAt(const QDateTime &dt) { m_appliedAt = dt; }
  void setReviewedAt(const QDateTime &dt) { m_reviewedAt = dt; }
  void setCreatedAt(const QDateTime &dt) { m_createdAt = dt; }

  // Utility
  static Status statusFromString(const QString &str);
  static QString statusToString(Status status);
  void submit();
  void setStatusWithReview(Status status, int reviewerId);
  QString getInfo() const;

private:
  int m_id;
  int m_animalId;
  int m_applicantId;
  int m_reviewedBy;
  QString m_applicantName;
  QString m_applicantPhone;
  QString m_applicantAddress;
  QString m_homeType;
  QString m_experience;
  QString m_applicationText;
  QString m_applicantInfo;
  QString m_homeEnvironment;
  QString m_experienceWithPets;
  QString m_reasonForAdoption;
  Status m_status;
  QString m_adminNotes;
  QString m_rejectionReason;
  QDateTime m_appliedAt;
  QDateTime m_reviewedAt;
  QDateTime m_createdAt;
  QDateTime m_updatedAt;
};

#endif // ADOPTIONAPPLICATION_H
