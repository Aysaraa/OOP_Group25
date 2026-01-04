/**
 * @file species.cpp
 * @brief Implementation of the Species class.
 */

#include "species.h"

Species::Species() : m_id(-1) {}

Species::Species(int id, const QString &name) : m_id(id), m_name(name) {}

QString Species::getInfo() const {
  return QString("%1: %2").arg(m_name, m_description);
}
