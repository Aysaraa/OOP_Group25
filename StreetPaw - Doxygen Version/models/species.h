#ifndef SPECIES_H
#define SPECIES_H

#include <QDateTime>
#include <QString>

/**
 * @brief Represents an animal species.
 *
 * Defines different species of animals managed by the system (e.g., Cat, Dog).
 */
class Species {
public:
  /** @brief Default constructor. */
  Species();
  /**
   * @brief Constructs a species.
   * @param id The species ID.
   * @param name The name of the species.
   */
  Species(int id, const QString &name);

  // Getters
  int getId() const { return m_id; }
  QString getName() const { return m_name; }
  QString getDescription() const { return m_description; }
  QDateTime getCreatedAt() const { return m_createdAt; }

  // Setters
  void setId(int id) { m_id = id; }
  void setName(const QString &name) { m_name = name; }
  void setDescription(const QString &desc) { m_description = desc; }

  // Utility
  QString getInfo() const;

private:
  int m_id;
  QString m_name;
  QString m_description;
  QDateTime m_createdAt;
};

#endif // SPECIES_H
