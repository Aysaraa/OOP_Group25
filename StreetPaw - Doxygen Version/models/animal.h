#ifndef ANIMAL_H
#define ANIMAL_H

#include <QDateTime>
#include <QString>

/**
 * @brief Represents an animal in the shelter or on the street.
 *
 * Stores information about the animal's identity, species, physical
 * characteristics, health status, location, and adoptability.
 */
class Animal {
public:
  /**
   * @brief The current status of the animal.
   */
  enum class Status {
    NeedsMedicalCheck, ///< Needs a medical examination.
    UnderTreatment,    ///< Currently undergoing medical treatment.
    Healthy,           ///< Healthy and stable.
    Neutered,          ///< Has been neutered/spayed.
    Adopted,           ///< Has been adopted.
    Deceased           ///< Has passed away.
  };

  /** @brief Default constructor. */
  Animal();
  /**
   * @brief Constructs an animal with identity details.
   * @param id The animal's unique ID.
   * @param name The name of the animal.
   * @param speciesId The ID of the species.
   */
  Animal(int id, const QString &name, int speciesId);

  // Getters
  int getId() const { return m_id; }
  QString getName() const { return m_name; }
  int getSpeciesId() const { return m_speciesId; }
  QString getBreed() const { return m_breed; }
  QString getAgeEstimate() const { return m_ageEstimate; }
  QString getGender() const { return m_gender; }
  QString getColor() const { return m_color; }
  QString getLocation() const { return m_location; }
  double getLatitude() const { return m_latitude; }
  double getLongitude() const { return m_longitude; }
  Status getStatus() const { return m_status; }
  QString getStatusString() const;
  QString getDescription() const { return m_description; }
  QString getPhoto() const { return m_photo; }
  bool isNeutered() const { return m_isNeutered; }
  bool isVaccinated() const { return m_isVaccinated; }
  bool isAdoptable() const { return m_isAdoptable; }
  int getReportedBy() const { return m_reportedBy; }
  QDateTime getCreatedAt() const { return m_createdAt; }
  QDateTime getUpdatedAt() const { return m_updatedAt; }

  // Setters
  void setId(int id) { m_id = id; }
  void setName(const QString &name) { m_name = name; }
  void setSpeciesId(int id) { m_speciesId = id; }
  void setBreed(const QString &breed) { m_breed = breed; }
  void setAgeEstimate(const QString &age) { m_ageEstimate = age; }
  void setGender(const QString &gender) { m_gender = gender; }
  void setColor(const QString &color) { m_color = color; }
  void setLocation(const QString &location) { m_location = location; }
  void setLatitude(double lat) { m_latitude = lat; }
  void setLongitude(double lon) { m_longitude = lon; }
  void setStatus(Status status) { m_status = status; }
  void setDescription(const QString &desc) { m_description = desc; }
  void setPhoto(const QString &photo) { m_photo = photo; }
  void setNeutered(bool neutered) { m_isNeutered = neutered; }
  void setVaccinated(bool vaccinated) { m_isVaccinated = vaccinated; }
  void setAdoptable(bool adoptable) { m_isAdoptable = adoptable; }
  void setReportedBy(int userId) { m_reportedBy = userId; }
  void setCreatedAt(const QDateTime &dt) { m_createdAt = dt; }
  void setUpdatedAt(const QDateTime &dt) { m_updatedAt = dt; }

  // Utility
  static Status statusFromString(const QString &statusStr);
  static QString statusToString(Status status);
  QString getSummary() const;

private:
  int m_id;
  QString m_name;
  int m_speciesId;
  QString m_breed;
  QString m_ageEstimate;
  QString m_gender;
  QString m_color;
  QString m_location;
  double m_latitude;
  double m_longitude;
  Status m_status;
  QString m_description;
  QString m_photo;
  bool m_isNeutered;
  bool m_isVaccinated;
  bool m_isAdoptable;
  int m_reportedBy;
  QDateTime m_createdAt;
  QDateTime m_updatedAt;
};

#endif // ANIMAL_H
