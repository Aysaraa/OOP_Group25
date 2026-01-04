/**
 * @file statsservice.cpp
 * @brief Implementation of the StatsService class.
 */

#include "statsservice.h"
#include "animalservice.h"
#include "emergencyservice.h"
#include "feedingservice.h"
#include "userrepository.h"

StatsService &StatsService::instance() {
  static StatsService instance;
  return instance;
}

DashboardStats StatsService::getDashboardStats() {
  DashboardStats stats;

  // Animal stats
  auto &animalService = AnimalService::instance();
  stats.totalAnimals = animalService.getTotalCount();
  stats.catCount = animalService.getCatCount();
  stats.dogCount = animalService.getDogCount();
  stats.adoptableCount = animalService.getAdoptableCount();
  stats.adoptedCount = animalService.getCountByStatus(Animal::Status::Adopted);
  stats.needsMedicalCount =
      animalService.getCountByStatus(Animal::Status::NeedsMedicalCheck);

  // Feeding stats
  auto &feedingService = FeedingService::instance();
  stats.activeFeedingSpots = feedingService.getActiveSpotCount();
  stats.feedingsToday = feedingService.getTodayFeedingsCount();
  stats.spotsNeedingFeeding = feedingService.getSpotsNeedingFeedingCount();

  // Emergency stats
  auto &emergencyService = EmergencyService::instance();
  stats.openEmergencies = emergencyService.getOpenCount();
  stats.criticalEmergencies = emergencyService.getCriticalCount();

  // User stats
  UserRepository userRepo;
  stats.totalUsers = userRepo.countAll();
  stats.volunteerCount = userRepo.countByRole(User::Role::VolunteerCaretaker);
  stats.vetCount = userRepo.countByRole(User::Role::VolunteerVet);

  return stats;
}

int StatsService::getTotalAnimals() {
  return AnimalService::instance().getTotalCount();
}

int StatsService::getCatCount() {
  return AnimalService::instance().getCatCount();
}

int StatsService::getDogCount() {
  return AnimalService::instance().getDogCount();
}

int StatsService::getAdoptableCount() {
  return AnimalService::instance().getAdoptableCount();
}

int StatsService::getAdoptedCount() {
  return AnimalService::instance().getCountByStatus(Animal::Status::Adopted);
}

int StatsService::getActiveFeedingSpots() {
  return FeedingService::instance().getActiveSpotCount();
}

int StatsService::getFeedingsToday() {
  return FeedingService::instance().getTodayFeedingsCount();
}

int StatsService::getSpotsNeedingFeeding() {
  return FeedingService::instance().getSpotsNeedingFeedingCount();
}

int StatsService::getOpenEmergencies() {
  return EmergencyService::instance().getOpenCount();
}

int StatsService::getCriticalEmergencies() {
  return EmergencyService::instance().getCriticalCount();
}

int StatsService::getTotalUsers() {
  UserRepository userRepo;
  return userRepo.countAll();
}

int StatsService::getVolunteerCount() {
  UserRepository userRepo;
  return userRepo.countByRole(User::Role::VolunteerCaretaker);
}

int StatsService::getVetCount() {
  UserRepository userRepo;
  return userRepo.countByRole(User::Role::VolunteerVet);
}
