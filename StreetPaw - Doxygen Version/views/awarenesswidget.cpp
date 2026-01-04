/**
 * @file awarenesswidget.cpp
 * @brief Implementation of the AwarenessWidget class.
 *
 * This file contains the implementation of the AwarenessWidget, which provides
 * educational content, tips, emergency guides, and legal information regarding
 * animal welfare.
 */

#include "awarenesswidget.h"

#include <QDebug>
#include <QFrame>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QStackedWidget>
#include <QVBoxLayout>

AwarenessWidget::AwarenessWidget(QWidget *parent) : QWidget(parent) {
  setupUI();
  setupStyles();
  setupConnections();
  loadArticles();
}

void AwarenessWidget::setupUI() {
  QVBoxLayout *mainLayout = new QVBoxLayout(this);
  mainLayout->setSpacing(15);
  mainLayout->setContentsMargins(0, 0, 0, 0);

  QHBoxLayout *searchBar = new QHBoxLayout();
  m_searchInput = new QLineEdit();
  m_searchInput->setPlaceholderText("Search articles, tips, and guides...");
  m_searchInput->setClearButtonEnabled(true);
  m_searchInput->setFixedHeight(45);
  searchBar->addWidget(m_searchInput);
  mainLayout->addLayout(searchBar);

  m_tabWidget = new QTabWidget();

  m_articlesContainer = new QWidget();
  QVBoxLayout *articlesLayout = new QVBoxLayout(m_articlesContainer);
  articlesLayout->setContentsMargins(0, 10, 0, 0);

  QStackedWidget *articlesStack = new QStackedWidget();
  articlesStack->setObjectName("articlesStack");

  m_listView = new QWidget();
  QVBoxLayout *listLayout = new QVBoxLayout(m_listView);
  listLayout->setContentsMargins(0, 0, 0, 0);

  m_articlesList = new QListWidget();
  m_articlesList->setSpacing(8);
  m_articlesList->setAlternatingRowColors(false);
  listLayout->addWidget(m_articlesList);

  articlesStack->addWidget(m_listView);

  m_detailView = new QWidget();
  QVBoxLayout *detailLayout = new QVBoxLayout(m_detailView);
  detailLayout->setContentsMargins(0, 0, 0, 0);

  QHBoxLayout *detailHeader = new QHBoxLayout();
  m_backBtn = new QPushButton("Back to Articles");
  m_backBtn->setFixedHeight(40);
  detailHeader->addWidget(m_backBtn);
  detailHeader->addStretch();
  detailLayout->addLayout(detailHeader);

  m_articleTitle = new QLabel();
  m_articleTitle->setObjectName("articleTitle");
  m_articleTitle->setWordWrap(true);
  detailLayout->addWidget(m_articleTitle);

  m_articleContent = new QTextBrowser();
  m_articleContent->setOpenExternalLinks(true);
  detailLayout->addWidget(m_articleContent);

  articlesStack->addWidget(m_detailView);

  articlesLayout->addWidget(articlesStack);
  m_tabWidget->addTab(m_articlesContainer, "Articles");

  QWidget *tipsTab = new QWidget();
  QVBoxLayout *tipsLayout = new QVBoxLayout(tipsTab);
  tipsLayout->setContentsMargins(10, 15, 10, 10);

  QLabel *tipsHeader = new QLabel("Quick Tips for Animal Care");
  tipsHeader->setStyleSheet("font-size: 18px; font-weight: bold; color: "
                            "#2d3748; margin-bottom: 10px;");
  tipsLayout->addWidget(tipsHeader);

  m_tipsList = new QListWidget();
  m_tipsList->setSpacing(10);
  m_tipsList->setWordWrap(true);

  QStringList tips = {
      "Always provide fresh water along with food for stray animals",
      "If you find an injured animal, contact a local vet or call 153 "
      "(Municipality)",
      "Approach stray animals slowly and calmly to avoid startling them",
      "Avoid giving chocolate, onions, grapes, or xylitol to dogs - they are "
      "toxic",
      "Cats are lactose intolerant - water is better than milk",
      "In hot weather, ensure animals have access to shade and water",
      "In cold weather, check under your car hood - cats often sleep near warm "
      "engines",
      "Regular vaccinations protect animals from deadly diseases like rabies",
      "Report any signs of animal abuse to ALO 174 or local authorities",
      "Consider adopting from shelters instead of buying from pet shops",
      "Spaying/neutering helps control the stray population humanely",
      "Learn to recognize signs of illness: lethargy, loss of appetite, "
      "unusual behavior",
      "Keep feeding areas clean to prevent disease spread",
      "Save local animal rescue numbers in your phone for emergencies",
      "Knock on your car hood before starting - cats hide in engine "
      "compartments",
      "Do not feed animals with bones - they can cause internal injuries",
      "Street animals are protected by law in Turkey - harming them is a crime",
      "If you see a lost pet, check for a microchip at the nearest vet",
      "During Ramadan and holidays, ensure animals are still being fed",
      "Even small acts of kindness can save an animal's life"};

  for (const QString &tip : tips) {
    QListWidgetItem *item = new QListWidgetItem(tip);
    item->setFlags(item->flags() & ~Qt::ItemIsSelectable);
    m_tipsList->addItem(item);
  }

  tipsLayout->addWidget(m_tipsList);
  m_tabWidget->addTab(tipsTab, "Quick Tips");

  QWidget *emergencyTab = new QWidget();
  QVBoxLayout *emergencyLayout = new QVBoxLayout(emergencyTab);
  emergencyLayout->setContentsMargins(10, 15, 10, 10);

  m_emergencyInfo = new QTextBrowser();
  m_emergencyInfo->setOpenExternalLinks(true);
  m_emergencyInfo->setHtml(R"(
        <style>
            body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; line-height: 1.6; color: #2d3748; }
            h1 { color: #e53e3e; font-size: 24px; margin-bottom: 20px; }
            h2 { color: #c53030; font-size: 18px; margin-top: 25px; margin-bottom: 10px; border-bottom: 2px solid #fed7d7; padding-bottom: 5px; }
            h3 { color: #742a2a; font-size: 16px; margin-top: 15px; }
            ul { margin-left: 20px; }
            li { margin-bottom: 8px; }
            .warning { background-color: #fff5f5; border-left: 4px solid #e53e3e; padding: 15px; margin: 15px 0; border-radius: 4px; }
            .info { background-color: #ebf8ff; border-left: 4px solid #4299e1; padding: 15px; margin: 15px 0; border-radius: 4px; }
            .success { background-color: #f0fff4; border-left: 4px solid #48bb78; padding: 15px; margin: 15px 0; border-radius: 4px; }
            .phone { font-size: 18px; font-weight: bold; color: #e53e3e; }
        </style>

        <h1>Emergency Animal Care Guide</h1>

        <div class="warning">
            <strong>Important:</strong> If you find a severely injured animal, do not attempt treatment yourself.
            Contact a veterinarian or animal rescue organization immediately.
        </div>

        <h2>Emergency Phone Numbers (Turkey)</h2>
        <div class="info">
            <p><span class="phone">153</span> - Municipality Veterinary Services (Belediye Veteriner)</p>
            <p><span class="phone">174</span> - ALO 174 Animal Rights Hotline (Hayvan Haklari Hatti)</p>
            <p><span class="phone">156</span> - Gendarmerie (for rural areas)</p>
            <p><span class="phone">155</span> - Police (for animal abuse reports)</p>
            <p><span class="phone">122</span> - AFAD (Disaster situations)</p>
        </div>

        <h2>What to Do When You Find an Injured Animal</h2>
        <ol>
            <li><strong>Stay Calm:</strong> Approach slowly and speak softly</li>
            <li><strong>Assess the Situation:</strong> Check for immediate dangers (traffic, other animals)</li>
            <li><strong>Protect Yourself:</strong> Injured animals may bite or scratch out of fear</li>
            <li><strong>Call for Help:</strong> Contact 153 or a local animal rescue organization</li>
            <li><strong>Provide Basic Care:</strong> Keep the animal warm and calm while waiting for help</li>
            <li><strong>Do Not Feed:</strong> Do not give food or water to severely injured animals</li>
        </ol>

        <h2>Basic First Aid</h2>

        <h3>Bleeding</h3>
        <ul>
            <li>Apply gentle pressure with a clean cloth</li>
            <li>Do not remove the cloth if blood soaks through - add another layer</li>
            <li>Seek veterinary care immediately for severe bleeding</li>
        </ul>

        <h3>Fractures</h3>
        <ul>
            <li>Do not attempt to set the bone</li>
            <li>Minimize movement of the injured area</li>
            <li>Transport carefully on a flat surface (cardboard box works well)</li>
        </ul>

        <h3>Heatstroke (Common in Turkish summers)</h3>
        <ul>
            <li>Move the animal to a cool, shaded area immediately</li>
            <li>Apply cool (not ice cold) water to the body</li>
            <li>Focus on paw pads, ears, and belly</li>
            <li>Offer small amounts of water to drink</li>
            <li>Seek veterinary care - heatstroke can be fatal</li>
        </ul>

        <h3>Poisoning</h3>
        <ul>
            <li>Try to identify what the animal consumed</li>
            <li>Do NOT induce vomiting unless instructed by a vet</li>
            <li>Common poisons: rat poison, antifreeze, certain plants, chocolate</li>
            <li>Call a vet immediately with details of the substance</li>
        </ul>

        <h3>Car Accidents</h3>
        <ul>
            <li>Do not move the animal unless it's in immediate danger</li>
            <li>Check for breathing and consciousness</li>
            <li>Cover with a blanket to prevent shock</li>
            <li>Call 153 or transport carefully to nearest vet</li>
        </ul>

        <h2>Recognizing Emergency Signs</h2>
        <ul>
            <li><strong>Difficulty breathing</strong> - gasping, wheezing, blue gums</li>
            <li><strong>Severe bleeding</strong> - blood that won't stop</li>
            <li><strong>Inability to stand or walk</strong></li>
            <li><strong>Seizures</strong></li>
            <li><strong>Unconsciousness</strong></li>
            <li><strong>Extreme pain</strong> - crying, aggression when touched</li>
            <li><strong>Bloated abdomen</strong> - especially in large dogs</li>
            <li><strong>Eye injuries</strong></li>
            <li><strong>Not eating or drinking for more than 24 hours</strong></li>
        </ul>

        <h2>Seasonal Emergencies in Turkey</h2>

        <h3>Summer (June - September)</h3>
        <ul>
            <li>Heatstroke is very common - always provide shade and water</li>
            <li>Hot asphalt can burn paw pads - avoid midday walks</li>
            <li>Never leave animals in parked cars</li>
            <li>Watch for dehydration signs</li>
        </ul>

        <h3>Winter (December - March)</h3>
        <ul>
            <li>Hypothermia risk for outdoor animals</li>
            <li>Cats sleep in car engines for warmth - knock before starting</li>
            <li>Antifreeze poisoning increases - it tastes sweet to animals</li>
            <li>Provide insulated shelters for street animals</li>
        </ul>

        <div class="success">
            <strong>Remember:</strong> Your quick action can save an animal's life.
            Even if you cannot provide medical care, getting help quickly is the most important thing you can do.
            Turkish law protects all animals - you have the right to help them.
        </div>
    )");

  emergencyLayout->addWidget(m_emergencyInfo);
  m_tabWidget->addTab(emergencyTab, "Emergency Guide");

  QWidget *lawsTab = new QWidget();
  QVBoxLayout *lawsLayout = new QVBoxLayout(lawsTab);
  lawsLayout->setContentsMargins(10, 15, 10, 10);

  QTextBrowser *lawsInfo = new QTextBrowser();
  lawsInfo->setOpenExternalLinks(true);
  lawsInfo->setHtml(R"(
        <style>
            body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; line-height: 1.6; color: #2d3748; }
            h1 { color: #667eea; font-size: 24px; margin-bottom: 20px; }
            h2 { color: #5a67d8; font-size: 18px; margin-top: 25px; margin-bottom: 10px; }
            h3 { color: #434190; font-size: 16px; margin-top: 15px; }
            .card { background-color: #f7fafc; border: 1px solid #e2e8f0; border-radius: 10px; padding: 20px; margin: 15px 0; }
            .law { background-color: #faf5ff; border-left: 4px solid #9f7aea; padding: 15px; margin: 15px 0; border-radius: 4px; }
            .penalty { background-color: #fff5f5; border-left: 4px solid #e53e3e; padding: 15px; margin: 15px 0; border-radius: 4px; }
            .right { background-color: #f0fff4; border-left: 4px solid #48bb78; padding: 15px; margin: 15px 0; border-radius: 4px; }
        </style>

        <h1>Animal Rights Laws in Turkey</h1>

        <div class="law">
            <strong>Law No. 5199 - Animal Protection Law (Hayvan Koruma Kanunu)</strong><br>
            Enacted in 2004, amended in 2021 with stricter penalties.
            This law recognizes animals as living beings, not property.
        </div>

        <h2>Key Provisions</h2>

        <div class="card">
            <h3>Article 4 - Basic Principles</h3>
            <ul>
                <li>All animals have the right to live and be treated well</li>
                <li>Animals cannot be subjected to torture or mistreatment</li>
                <li>Necessary measures must be taken for animal welfare</li>
                <li>Street animals have the right to live in their natural habitat</li>
            </ul>
        </div>

        <div class="card">
            <h3>Article 5 - Care Responsibilities</h3>
            <ul>
                <li>Animal owners must provide proper food, water, and shelter</li>
                <li>Animals must receive necessary veterinary care</li>
                <li>Animals cannot be abandoned</li>
                <li>Working animals cannot be overworked</li>
            </ul>
        </div>

        <div class="card">
            <h3>Article 14 - Prohibited Acts</h3>
            <ul>
                <li>Torturing or mistreating animals</li>
                <li>Killing animals without valid reason</li>
                <li>Animal fighting (dog fights, cock fights, etc.)</li>
                <li>Sexual abuse of animals</li>
                <li>Using animals for begging</li>
                <li>Abandoning domestic animals</li>
                <li>Performing surgery without anesthesia</li>
            </ul>
        </div>

        <h2>Penalties (2021 Amendment)</h2>

        <div class="penalty">
            <h3>For Killing an Animal</h3>
            <p><strong>Prison sentence: 1 to 3 years</strong></p>
            <p>If done with torture: up to 4 years</p>
        </div>

        <div class="penalty">
            <h3>For Torturing or Mistreating Animals</h3>
            <p><strong>Prison sentence: 6 months to 3 years</strong></p>
        </div>

        <div class="penalty">
            <h3>For Abandoning Pets</h3>
            <p><strong>Administrative fine: 3,000 - 10,000 TL</strong></p>
        </div>

        <div class="penalty">
            <h3>For Animal Fighting</h3>
            <p><strong>Prison sentence: 1 to 3 years</strong></p>
            <p>Plus administrative fines</p>
        </div>

        <h2>Your Rights as a Citizen</h2>

        <div class="right">
            <h3>You Have the Right To:</h3>
            <ul>
                <li>Feed and care for street animals</li>
                <li>Report animal abuse to authorities (ALO 174)</li>
                <li>Request veterinary assistance from municipalities</li>
                <li>File a criminal complaint for animal crimes</li>
                <li>Demand action from local authorities for injured animals</li>
            </ul>
        </div>

        <h2>Municipality Responsibilities</h2>

        <div class="card">
            <ul>
                <li>Establish and operate animal shelters</li>
                <li>Provide veterinary services for street animals</li>
                <li>Implement Trap-Neuter-Return (TNR) programs</li>
                <li>Vaccinate street animals against rabies</li>
                <li>Respond to injured animal reports</li>
                <li>Maintain feeding stations in public areas</li>
            </ul>
        </div>

        <h2>How to Report Animal Abuse</h2>

        <div class="card">
            <ol>
                <li><strong>Document the situation:</strong> Take photos/videos if safe</li>
                <li><strong>Note details:</strong> Location, date, time, description</li>
                <li><strong>Call ALO 174:</strong> National animal rights hotline</li>
                <li><strong>File a complaint:</strong> At the nearest police station or online through e-Devlet</li>
                <li><strong>Contact NGOs:</strong> HAYTAP, SHKD, local animal rights groups</li>
            </ol>
        </div>
    )");

  lawsLayout->addWidget(lawsInfo);
  m_tabWidget->addTab(lawsTab, "Animal Laws");

  QWidget *resourcesTab = new QWidget();
  QVBoxLayout *resourcesLayout = new QVBoxLayout(resourcesTab);
  resourcesLayout->setContentsMargins(10, 15, 10, 10);

  QTextBrowser *resourcesInfo = new QTextBrowser();
  resourcesInfo->setOpenExternalLinks(true);
  resourcesInfo->setHtml(R"(
        <style>
            body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; line-height: 1.6; color: #2d3748; }
            h1 { color: #667eea; font-size: 24px; margin-bottom: 20px; }
            h2 { color: #5a67d8; font-size: 18px; margin-top: 25px; margin-bottom: 10px; }
            .card { background-color: #f7fafc; border: 1px solid #e2e8f0; border-radius: 10px; padding: 20px; margin: 15px 0; }
            .card h3 { color: #2d3748; margin-top: 0; }
            a { color: #667eea; text-decoration: none; }
            a:hover { text-decoration: underline; }
            .contact { background-color: #ebf8ff; padding: 10px 15px; border-radius: 6px; margin: 5px 0; }
        </style>

        <h1>Helpful Resources</h1>

        <h2>National Organizations</h2>

        <div class="card">
            <h3>HAYTAP - Animal Rights Federation</h3>
            <p>Turkey's largest animal rights organization</p>
            <div class="contact">Website: haytap.org</div>
            <div class="contact">Phone: 0850 255 0 174</div>
            <ul>
                <li>Legal support for animal abuse cases</li>
                <li>Nationwide volunteer network</li>
                <li>Educational programs</li>
            </ul>
        </div>

        <div class="card">
            <h3>SHKD - Street Animals Protection Association</h3>
            <p>Focuses on street animal welfare</p>
            <ul>
                <li>TNR (Trap-Neuter-Return) programs</li>
                <li>Feeding programs</li>
                <li>Adoption services</li>
            </ul>
        </div>

        <div class="card">
            <h3>TARSAV - Animal Rescue Association</h3>
            <p>Emergency animal rescue operations</p>
            <ul>
                <li>24/7 rescue services in major cities</li>
                <li>Rehabilitation centers</li>
                <li>Wildlife rescue</li>
            </ul>
        </div>

        <h2>Government Resources</h2>

        <div class="card">
            <h3>Ministry of Agriculture and Forestry</h3>
            <p>Responsible for animal welfare regulations</p>
            <div class="contact">Website: tarimorman.gov.tr</div>
            <div class="contact">ALO 174 - Animal Rights Hotline</div>
        </div>

        <div class="card">
            <h3>Municipality Veterinary Services</h3>
            <p>Every municipality is required to provide:</p>
            <ul>
                <li>Free veterinary care for street animals</li>
                <li>Animal shelter services</li>
                <li>TNR programs</li>
                <li>Injured animal transport</li>
            </ul>
            <div class="contact">Call 153 for your local municipality</div>
        </div>

        <h2>Online Platforms</h2>

        <div class="card">
            <h3>Patiliyo</h3>
            <p>Pet adoption and lost/found pet platform</p>
            <div class="contact">Website: patiliyo.com</div>
        </div>

        <div class="card">
            <h3>Petlebi</h3>
            <p>Pet supplies and veterinary services</p>
            <div class="contact">Website: petlebi.com</div>
        </div>

        <div class="card">
            <h3>Mama Dost</h3>
            <p>Donate food to animal shelters</p>
            <div class="contact">Website: mamadost.com</div>
        </div>

        <h2>How to Help</h2>

        <div class="card">
            <h3>Volunteer Opportunities</h3>
            <ul>
                <li><strong>Feeding programs:</strong> Help feed street animals in your neighborhood</li>
                <li><strong>Foster care:</strong> Temporarily house animals until adoption</li>
                <li><strong>Transport:</strong> Help transport injured animals to vets</li>
                <li><strong>Shelter volunteering:</strong> Help at local animal shelters</li>
                <li><strong>Social media:</strong> Share adoption posts and lost pet alerts</li>
            </ul>
        </div>

        <div class="card">
            <h3>Donation Options</h3>
            <ul>
                <li><strong>Money donations:</strong> To registered animal welfare NGOs</li>
                <li><strong>Food donations:</strong> Cat/dog food to shelters or feeding groups</li>
                <li><strong>Medical fund:</strong> Sponsor veterinary treatments</li>
                <li><strong>Supplies:</strong> Blankets, bowls, carriers, medicines</li>
            </ul>
        </div>

        <h2>Educational Materials</h2>

        <div class="card">
            <h3>Free Resources</h3>
            <ul>
                <li>HAYTAP educational brochures (downloadable)</li>
                <li>Ministry of Education animal welfare curriculum</li>
                <li>Veterinary faculty public seminars</li>
                <li>Social media awareness campaigns</li>
            </ul>
        </div>

        <h2>Useful Apps</h2>

        <div class="card">
            <ul>
                <li><strong>e-Devlet:</strong> File animal abuse complaints online</li>
                <li><strong>Patiliyo:</strong> Adoption and lost pet services</li>
                <li><strong>BiSahipLen:</strong> Pet adoption platform</li>
                <li><strong>PetApp:</strong> Veterinary appointment booking</li>
            </ul>
        </div>
    )");

  resourcesLayout->addWidget(resourcesInfo);
  m_tabWidget->addTab(resourcesTab, "Resources");

  mainLayout->addWidget(m_tabWidget);
}

void AwarenessWidget::setupStyles() {
  QString style = R"(
        QTabWidget::pane {
            border: 1px solid #e2e8f0;
            border-radius: 10px;
            background-color: white;
        }
        QTabBar::tab {
            padding: 12px 25px;
            margin-right: 5px;
            border-top-left-radius: 8px;
            border-top-right-radius: 8px;
            background-color: #e2e8f0;
            color: #4a5568;
            font-weight: bold;
        }
        QTabBar::tab:selected {
            background-color: white;
            color: #667eea;
        }
        QTabBar::tab:hover:!selected {
            background-color: #edf2f7;
        }

        QLineEdit {
            padding: 12px 15px;
            border: 2px solid #e2e8f0;
            border-radius: 10px;
            font-size: 14px;
            background-color: white;
        }
        QLineEdit:focus {
            border-color: #667eea;
        }

        QListWidget {
            background-color: white;
            border: none;
            border-radius: 8px;
            font-size: 14px;
        }
        QListWidget::item {
            padding: 15px;
            border-bottom: 1px solid #edf2f7;
            border-radius: 8px;
            margin: 4px 8px;
        }
        QListWidget::item:hover {
            background-color: #f7fafc;
        }
        QListWidget::item:selected {
            background-color: #ebf4ff;
            color: #2d3748;
        }

        QTextBrowser {
            background-color: white;
            border: none;
            border-radius: 8px;
            padding: 15px;
            font-size: 14px;
        }

        #articleTitle {
            font-size: 24px;
            font-weight: bold;
            color: #2d3748;
            padding: 10px 0;
        }

        #backBtn {
            background-color: #e2e8f0;
            color: #4a5568;
            border: none;
            border-radius: 8px;
            padding: 10px 20px;
            font-weight: bold;
        }
        #backBtn:hover {
            background-color: #cbd5e0;
        }
    )";

  setStyleSheet(style);
  m_backBtn->setObjectName("backBtn");
}

void AwarenessWidget::setupConnections() {
  connect(m_searchInput, &QLineEdit::textChanged, this,
          &AwarenessWidget::onSearchTextChanged);
  connect(m_articlesList, &QListWidget::itemClicked, this,
          &AwarenessWidget::onArticleClicked);
  connect(m_backBtn, &QPushButton::clicked, this,
          &AwarenessWidget::onBackToListClicked);
}

void AwarenessWidget::loadArticles() {
  m_articles = {{"How to Care for Street Cats", "Cat Care",
                 "Learn the basics of providing food, water, and shelter for "
                 "stray cats in your neighborhood.",
                 R"(<h2>How to Care for Street Cats</h2>
            <p>Street cats are a common sight in Turkey. With proper care, they can live healthy lives in their communities. Here's how you can help:</p>

            <h3>Providing Food</h3>
            <ul>
                <li>Feed at regular times each day - cats learn schedules quickly</li>
                <li>Use quality cat food (wet or dry) - avoid giving human food scraps</li>
                <li>Never give milk - most cats are lactose intolerant</li>
                <li>Keep feeding areas clean to prevent disease</li>
                <li>Use shallow dishes that are easy to clean</li>
                <li>Consider multiple small feeding stations to reduce competition</li>
            </ul>

            <h3>Fresh Water</h3>
            <p>Always provide clean, fresh water. This is especially important in Turkish summers when temperatures can exceed 40°C. Change water at least twice daily and clean bowls regularly.</p>

            <h3>Shelter</h3>
            <ul>
                <li>Provide a dry, insulated shelter - styrofoam boxes work well</li>
                <li>Place shelters in quiet, protected areas away from traffic</li>
                <li>Add straw (not blankets) for bedding - it stays dry and warm</li>
                <li>Ensure the entrance is small (15cm) to keep out larger animals</li>
                <li>Elevate shelters slightly to prevent flooding</li>
                <li>Face entrance away from prevailing winds</li>
            </ul>

            <h3>Health Care</h3>
            <p>Contact your local municipality (153) for free TNR (Trap-Neuter-Return) services. Municipalities are required by law to provide:</p>
            <ul>
                <li>Free spaying/neutering</li>
                <li>Rabies vaccination</li>
                <li>Basic health check</li>
                <li>Ear tipping for identification</li>
            </ul>

            <h3>Winter Care Tips</h3>
            <p>Turkish winters can be harsh, especially in central and eastern regions:</p>
            <ul>
                <li>Check shelters regularly and replace wet bedding</li>
                <li>Increase food portions - cats need more calories in cold weather</li>
                <li>Use heated water bowls or change water frequently to prevent freezing</li>
                <li>Knock on car hoods before starting - cats often sleep in engine compartments</li>
            </ul>)",
                 "Cat Care"},
                {"Understanding Dog Body Language", "Dog Care",
                 "Learn to read dog signals to better understand their "
                 "emotions and approach them safely.",
                 R"(<h2>Understanding Dog Body Language</h2>
            <p>Dogs communicate primarily through body language. Understanding these signals is crucial for safely interacting with both pet and street dogs.</p>

            <h3>Happy and Relaxed</h3>
            <ul>
                <li>Relaxed body posture - weight evenly distributed</li>
                <li>Wagging tail at mid-height with loose movement</li>
                <li>Soft, relaxed ears in natural position</li>
                <li>Open mouth, relaxed tongue ("smiling")</li>
                <li>Play bow - front end down, back end up</li>
            </ul>

            <h3>Fearful or Anxious</h3>
            <ul>
                <li>Tail tucked between legs</li>
                <li>Ears flattened back against head</li>
                <li>Crouching or cowering, trying to appear smaller</li>
                <li>Avoiding eye contact, turning head away</li>
                <li>Yawning or lip licking (stress signals)</li>
                <li>Whale eye - showing whites of eyes</li>
                <li>Trembling or shaking</li>
            </ul>

            <h3>Warning Signs - Approach with Caution</h3>
            <ul>
                <li>Stiff, rigid body - weight forward</li>
                <li>Raised hackles (fur along the back standing up)</li>
                <li>Direct, hard stare</li>
                <li>Closed mouth with tension in face</li>
                <li>Tail held high and stiff, may be wagging stiffly</li>
                <li>Growling or showing teeth</li>
            </ul>

            <h3>How to Approach a Street Dog</h3>
            <ol>
                <li>Never approach a dog that is eating, sleeping, or caring for puppies</li>
                <li>Let the dog notice you first - don't surprise them</li>
                <li>Avoid direct eye contact - look at their chest instead</li>
                <li>Turn your body sideways - appear non-threatening</li>
                <li>Speak in a calm, soft voice</li>
                <li>Let the dog come to you - extend hand low, palm down</li>
                <li>If the dog shows fear or aggression, slowly back away</li>
            </ol>

            <h3>What NOT to Do</h3>
            <ul>
                <li>Never run from a dog - it triggers chase instinct</li>
                <li>Don't scream or make sudden movements</li>
                <li>Never corner a dog or block their escape route</li>
                <li>Don't reach over a dog's head</li>
                <li>Never disturb a mother with puppies</li>
            </ul>)",
                 "Dog Care"},
                {"TNR: Trap-Neuter-Return Programs", "Population Control",
                 "Understanding how TNR programs work and why they are the "
                 "most humane solution for street animals.",
                 R"(<h2>TNR: Trap-Neuter-Return Programs</h2>
            <p>Trap-Neuter-Return (TNR) is the most humane and effective method for managing street animal populations. In Turkey, municipalities are legally required to implement TNR programs.</p>

            <h3>What is TNR?</h3>
            <ol>
                <li><strong>Trap:</strong> Animals are humanely captured using safe traps</li>
                <li><strong>Neuter:</strong> A veterinarian spays/neuters the animal</li>
                <li><strong>Return:</strong> The animal is returned to its original location</li>
            </ol>

            <h3>Why TNR Works</h3>
            <ul>
                <li><strong>Prevents reproduction:</strong> One female cat can produce up to 100 kittens in her lifetime</li>
                <li><strong>Stabilizes population:</strong> Neutered colonies naturally decrease over time</li>
                <li><strong>Reduces nuisance behaviors:</strong> Fighting, spraying, yowling decrease dramatically</li>
                <li><strong>Prevents vacuum effect:</strong> Removing animals only creates space for new ones</li>
                <li><strong>Improves health:</strong> Neutered animals are healthier and live longer</li>
            </ul>

            <h3>How to Request TNR Services</h3>
            <p>In Turkey, you can request free TNR services through:</p>
            <ul>
                <li>Call 153 (Municipality hotline)</li>
                <li>Apply through e-Devlet (government portal)</li>
                <li>Contact your local veterinary affairs department</li>
                <li>Work with local animal welfare NGOs</li>
            </ul>

            <h3>Identifying Neutered Animals</h3>
            <p>Neutered street animals have their left ear "tipped" - a small portion is surgically removed. This is:</p>
            <ul>
                <li>Done under anesthesia during surgery</li>
                <li>Completely painless</li>
                <li>A universal sign the animal is neutered</li>
                <li>Prevents re-trapping</li>
            </ul>

            <h3>Your Role in TNR</h3>
            <ul>
                <li>Report unneutered animals to your municipality</li>
                <li>Help monitor local animal populations</li>
                <li>Support TNR programs through volunteering or donations</li>
                <li>Educate neighbors about the benefits of TNR</li>
            </ul>)",
                 "Population Control"},
                {"Seasonal Care Guide for Turkey", "Seasonal Care",
                 "How to help street animals through Turkey's diverse seasonal "
                 "challenges.",
                 R"(<h2>Seasonal Care Guide for Turkey</h2>
            <p>Turkey's climate varies significantly by region. Here's how to help street animals through each season.</p>

            <h3>Summer (June - September)</h3>
            <p>Temperatures can exceed 40°C in many parts of Turkey.</p>
            <ul>
                <li><strong>Water is critical:</strong> Place multiple water bowls in shaded areas</li>
                <li><strong>Change water frequently:</strong> At least twice daily in extreme heat</li>
                <li><strong>Provide shade:</strong> Use cardboard boxes or create simple shelters</li>
                <li><strong>Feed in early morning or evening:</strong> When temperatures are cooler</li>
                <li><strong>Watch for heatstroke signs:</strong> Excessive panting, drooling, lethargy</li>
                <li><strong>Wet food spoils quickly:</strong> Remove uneaten wet food within 30 minutes</li>
            </ul>

            <h3>Autumn (October - November)</h3>
            <p>Preparation time for winter.</p>
            <ul>
                <li><strong>Increase food portions:</strong> Animals need to build fat reserves</li>
                <li><strong>Prepare winter shelters:</strong> Insulate and waterproof</li>
                <li><strong>Health check time:</strong> Report sick animals before winter</li>
                <li><strong>Stock up on supplies:</strong> Food prices may increase in winter</li>
            </ul>

            <h3>Winter (December - March)</h3>
            <p>Particularly harsh in Central Anatolia and Eastern Turkey.</p>
            <ul>
                <li><strong>Insulated shelters:</strong> Styrofoam boxes with straw bedding</li>
                <li><strong>Prevent water from freezing:</strong> Use deep bowls, change frequently</li>
                <li><strong>Increase caloric intake:</strong> Animals need 25-50% more food</li>
                <li><strong>Check car engines:</strong> Cats seek warmth in engine compartments</li>
                <li><strong>Clear snow from shelters:</strong> Ensure entrances aren't blocked</li>
                <li><strong>Watch for antifreeze:</strong> Sweet-tasting but deadly poison</li>
            </ul>

            <h3>Spring (April - May)</h3>
            <p>Kitten and puppy season begins.</p>
            <ul>
                <li><strong>TNR urgency:</strong> Request neutering before breeding season</li>
                <li><strong>Watch for nursing mothers:</strong> They need extra food</li>
                <li><strong>Orphan care:</strong> Contact rescues for abandoned babies</li>
                <li><strong>Parasite prevention:</strong> Fleas and ticks become active</li>
                <li><strong>Spring cleaning:</strong> Replace old bedding in shelters</li>
            </ul>

            <h3>Regional Considerations</h3>
            <ul>
                <li><strong>Coastal areas:</strong> Milder winters but humid summers</li>
                <li><strong>Central Anatolia:</strong> Extreme temperature variations</li>
                <li><strong>Eastern Turkey:</strong> Severe winters, short summers</li>
                <li><strong>Mediterranean:</strong> Hot, dry summers need extra water</li>
            </ul>)",
                 "Seasonal Care"},
                {"Recognizing and Reporting Animal Abuse", "Animal Safety",
                 "Learn to identify signs of animal abuse and how to report it "
                 "effectively in Turkey.",
                 R"(<h2>Recognizing and Reporting Animal Abuse</h2>
            <p>Animal abuse is a crime in Turkey under Law 5199. Knowing the signs and reporting procedures can save lives.</p>

            <h3>Physical Signs of Abuse</h3>
            <ul>
                <li>Visible wounds, cuts, or burns</li>
                <li>Untreated injuries or infections</li>
                <li>Extreme thinness - visible ribs, spine, hip bones</li>
                <li>Patches of missing fur</li>
                <li>Signs of being hit - flinching, cowering</li>
                <li>Limping or difficulty moving</li>
                <li>Collar embedded in neck (too tight)</li>
            </ul>

            <h3>Environmental Signs</h3>
            <ul>
                <li>No access to food or clean water</li>
                <li>Living in filthy conditions</li>
                <li>Left outside without shelter in extreme weather</li>
                <li>Chained or tied with very short rope</li>
                <li>Left in vehicles in hot weather</li>
                <li>Overcrowded conditions</li>
            </ul>

            <h3>Behavioral Signs</h3>
            <ul>
                <li>Extreme fear of people</li>
                <li>Unprovoked aggression</li>
                <li>Depression or withdrawal</li>
                <li>Repetitive behaviors (pacing, spinning)</li>
                <li>Excessive barking or crying</li>
            </ul>

            <h3>How to Report in Turkey</h3>

            <h4>Step 1: Document Everything</h4>
            <ul>
                <li>Take photos and videos (if safe to do so)</li>
                <li>Note the exact location</li>
                <li>Record date and time</li>
                <li>Describe what you observed</li>
                <li>Get witness information if possible</li>
            </ul>

            <h4>Step 2: Report to Authorities</h4>
            <ul>
                <li><strong>ALO 174:</strong> National animal rights hotline</li>
                <li><strong>155 (Police):</strong> For immediate intervention</li>
                <li><strong>156 (Gendarmerie):</strong> For rural areas</li>
                <li><strong>e-Devlet:</strong> File online complaint (permanent record)</li>
                <li><strong>Cumhuriyet Savciligi:</strong> File criminal complaint directly</li>
            </ul>

            <h4>Step 3: Follow Up</h4>
            <ul>
                <li>Contact NGOs like HAYTAP for legal support</li>
                <li>Ask for a case number and follow up</li>
                <li>Be prepared to provide testimony if needed</li>
            </ul>

            <h3>Important Notes</h3>
            <ul>
                <li><strong>Do not confront abusers directly</strong> - let authorities handle it</li>
                <li><strong>Do not take the animal</strong> - this could be considered theft</li>
                <li><strong>Your report can be anonymous</strong> - but named reports carry more weight</li>
                <li><strong>Persistence matters</strong> - follow up if authorities don't respond</li>
            </ul>)",
                 "Animal Safety"},
                {"First Aid Basics for Animals", "Emergency Care",
                 "Essential first aid knowledge for helping injured animals "
                 "before professional help arrives.",
                 R"(<h2>First Aid Basics for Animals</h2>
            <p>Knowing basic first aid can help stabilize an injured animal until you can get professional veterinary care.</p>

            <div style="background-color: #fff5f5; border-left: 4px solid #e53e3e; padding: 15px; margin: 15px 0;">
                <strong>Important:</strong> First aid is not a substitute for veterinary care. Always seek professional help for serious injuries. Call 153 for municipality veterinary services.
            </div>

            <h3>Safety First</h3>
            <ul>
                <li>Injured animals may bite or scratch out of fear and pain</li>
                <li>Approach slowly and speak in a calm, soothing voice</li>
                <li>Use a towel or blanket to handle if necessary</li>
                <li>Protect yourself - wear gloves if available</li>
            </ul>

            <h3>Bleeding Wounds</h3>
            <ol>
                <li>Apply firm pressure with a clean cloth</li>
                <li>Do not remove the cloth if blood soaks through - add more layers</li>
                <li>Elevate the wound if possible</li>
                <li>Apply pressure for at least 5 minutes</li>
                <li>Seek veterinary care immediately for severe bleeding</li>
            </ol>

            <h3>Suspected Fractures</h3>
            <ul>
                <li>Do NOT attempt to set or splint the bone</li>
                <li>Keep the animal as still as possible</li>
                <li>For transport, slide onto a flat surface (cardboard, board)</li>
                <li>Support the injured area during transport</li>
            </ul>

            <h3>Heatstroke</h3>
            <p>Signs: Heavy panting, drooling, red gums, vomiting, collapse</p>
            <ol>
                <li>Move to shade immediately</li>
                <li>Apply cool (NOT ice cold) water to body</li>
                <li>Focus on paw pads, ears, and belly</li>
                <li>Offer small amounts of water</li>
                <li>Use a fan if available</li>
                <li>Get to a vet immediately - heatstroke is life-threatening</li>
            </ol>

            <h3>Hypothermia</h3>
            <p>Signs: Shivering, lethargy, weak pulse, shallow breathing</p>
            <ol>
                <li>Move to a warm area</li>
                <li>Wrap in blankets or towels</li>
                <li>Use your body heat if necessary</li>
                <li>Warm slowly - rapid warming can cause shock</li>
                <li>Offer warm (not hot) water if conscious</li>
            </ol>

            <h3>Choking</h3>
            <ul>
                <li>Check mouth for visible obstructions</li>
                <li>Do NOT reach in blindly - you may push object deeper</li>
                <li>For small animals: hold upside down and pat back firmly</li>
                <li>For large dogs: Heimlich maneuver (pressure below rib cage)</li>
            </ul>

            <h3>Poisoning</h3>
            <ul>
                <li>Try to identify what was consumed</li>
                <li>Do NOT induce vomiting unless instructed by a vet</li>
                <li>Bring a sample of the poison to the vet if possible</li>
                <li>Common poisons: rat poison, antifreeze, chocolate, certain plants</li>
            </ul>

            <h3>Transport Tips</h3>
            <ul>
                <li>Keep the animal warm and calm</li>
                <li>Use a carrier, box, or secure container</li>
                <li>Support injured areas</li>
                <li>Drive smoothly, avoid sudden stops</li>
                <li>Have someone else drive if possible</li>
            </ul>)",
                 "Emergency Care"},
                {"Building Winter Shelters for Street Animals", "DIY Projects",
                 "Step-by-step guide to building effective winter shelters "
                 "from common materials.",
                 R"(<h2>Building Winter Shelters for Street Animals</h2>
            <p>A proper shelter can save lives during cold winters. Here's how to build effective shelters from inexpensive materials.</p>

            <h3>Basic Styrofoam Box Shelter</h3>
            <p>Materials needed:</p>
            <ul>
                <li>Large styrofoam cooler or box</li>
                <li>Straw (not hay or blankets)</li>
                <li>Duct tape</li>
                <li>Utility knife</li>
            </ul>
            <p>Instructions:</p>
            <ol>
                <li>Cut an entrance hole (15cm diameter for cats)</li>
                <li>Place entrance 5cm above the bottom to keep out rain</li>
                <li>Reinforce edges with duct tape</li>
                <li>Fill bottom third with straw</li>
                <li>Place in a protected area, entrance away from wind</li>
            </ol>

            <h3>Plastic Container Shelter</h3>
            <p>Materials needed:</p>
            <ul>
                <li>Large plastic storage container with lid</li>
                <li>Smaller container (fits inside)</li>
                <li>Styrofoam sheets or packing peanuts</li>
                <li>Straw</li>
            </ul>
            <p>Instructions:</p>
            <ol>
                <li>Cut entrance holes in both containers (aligned)</li>
                <li>Place smaller container inside larger one</li>
                <li>Fill gap between containers with styrofoam</li>
                <li>Add straw bedding inside</li>
                <li>Secure lid with bungee cords</li>
            </ol>

            <h3>Important Design Tips</h3>
            <ul>
                <li><strong>Size matters:</strong> Not too big - body heat should warm the space</li>
                <li><strong>Entrance size:</strong> 15cm for cats, just big enough for intended animal</li>
                <li><strong>Entrance placement:</strong> Off-center to create wind protection</li>
                <li><strong>Elevation:</strong> Place on pallets or bricks to prevent ground moisture</li>
                <li><strong>Drainage:</strong> Small holes in bottom in case of water entry</li>
            </ul>

            <h3>Bedding</h3>
            <ul>
                <li><strong>Use straw</strong> - it stays dry and insulates well</li>
                <li><strong>Avoid blankets/towels</strong> - they absorb moisture and freeze</li>
                <li><strong>Avoid hay</strong> - it absorbs moisture unlike straw</li>
                <li><strong>Replace bedding</strong> when wet or soiled</li>
            </ul>

            <h3>Placement Tips</h3>
            <ul>
                <li>Protected from wind - against a wall or fence</li>
                <li>Away from high traffic areas</li>
                <li>Visible to you for monitoring</li>
                <li>Near but not directly at feeding station</li>
                <li>Multiple shelters reduce competition</li>
            </ul>

            <h3>Maintenance</h3>
            <ul>
                <li>Check weekly for damage</li>
                <li>Clear snow from entrance</li>
                <li>Replace wet bedding immediately</li>
                <li>Secure against wind</li>
            </ul>)",
                 "DIY Projects"},
                {"Adopting from Shelters in Turkey", "Adoption",
                 "Everything you need to know about adopting a pet from "
                 "Turkish shelters and rescue organizations.",
                 R"(<h2>Adopting from Shelters in Turkey</h2>
            <p>Adopting a shelter animal gives them a second chance at life. Here's what you need to know about the adoption process in Turkey.</p>

            <h3>Why Adopt?</h3>
            <ul>
                <li>Save a life - shelters are often overcrowded</li>
                <li>Most shelter animals are already vaccinated and neutered</li>
                <li>Mixed breed animals are often healthier than purebreds</li>
                <li>Adult animals have established personalities</li>
                <li>Adoption fees are much lower than buying</li>
                <li>You're not supporting puppy mills or backyard breeders</li>
            </ul>

            <h3>Where to Adopt</h3>
            <ul>
                <li><strong>Municipality Shelters:</strong> Every major city has one</li>
                <li><strong>Private Shelters:</strong> Run by NGOs and volunteers</li>
                <li><strong>Foster Networks:</strong> Animals in temporary homes</li>
                <li><strong>Online Platforms:</strong> Patiliyo, BiSahipLen, social media groups</li>
            </ul>

            <h3>Adoption Requirements</h3>
            <p>Requirements vary but typically include:</p>
            <ul>
                <li>Valid ID (Kimlik)</li>
                <li>Proof of address</li>
                <li>Home visit (some organizations)</li>
                <li>Adoption contract</li>
                <li>Small adoption fee (covers vaccinations, neutering)</li>
            </ul>

            <h3>Before You Adopt</h3>
            <p>Ask yourself:</p>
            <ul>
                <li>Do I have time for daily care and attention?</li>
                <li>Can I afford food, vet care, and supplies?</li>
                <li>Does my living situation allow pets?</li>
                <li>Is my family on board with the decision?</li>
                <li>Am I prepared for a 15+ year commitment?</li>
            </ul>

            <h3>The Adoption Process</h3>
            <ol>
                <li><strong>Research:</strong> Visit shelters, browse online listings</li>
                <li><strong>Meet and greet:</strong> Spend time with potential pets</li>
                <li><strong>Application:</strong> Fill out adoption forms</li>
                <li><strong>Home check:</strong> Some organizations visit your home</li>
                <li><strong>Approval:</strong> Review and signing of adoption contract</li>
                <li><strong>Bring home:</strong> Pick up your new family member!</li>
            </ol>

            <h3>First Days at Home</h3>
            <ul>
                <li>Create a quiet, safe space for adjustment</li>
                <li>Introduce to home gradually</li>
                <li>Keep routine consistent</li>
                <li>Be patient - adjustment can take weeks</li>
                <li>Schedule a vet visit within the first week</li>
            </ul>

            <h3>After Adoption</h3>
            <ul>
                <li>Register your pet with your municipality</li>
                <li>Get pet insurance (optional but recommended)</li>
                <li>Microchip if not already done</li>
                <li>Stay in touch with the shelter - they appreciate updates!</li>
            </ul>)",
                 "Adoption"}};

  m_filteredArticles = m_articles;

  m_articlesList->clear();
  for (int i = 0; i < m_filteredArticles.size(); ++i) {
    const Article &article = m_filteredArticles[i];
    QListWidgetItem *item = new QListWidgetItem();
    item->setText(QString("%1\n%2").arg(article.title, article.summary));
    item->setData(Qt::UserRole, i);
    m_articlesList->addItem(item);
  }
}

void AwarenessWidget::onCategorySelected(int index) { Q_UNUSED(index); }

void AwarenessWidget::onArticleClicked(QListWidgetItem *item) {
  int index = item->data(Qt::UserRole).toInt();
  if (index >= 0 && index < m_filteredArticles.size()) {
    const Article &article = m_filteredArticles[index];
    showArticleContent(article.title, article.content);
  }
}

void AwarenessWidget::onSearchTextChanged(const QString &text) {
  QString search = text.trimmed().toLower();

  m_articlesList->clear();
  m_filteredArticles.clear();

  for (const Article &article : m_articles) {
    if (search.isEmpty() || article.title.toLower().contains(search) ||
        article.summary.toLower().contains(search) ||
        article.category.toLower().contains(search)) {
      m_filteredArticles.append(article);
    }
  }

  for (int i = 0; i < m_filteredArticles.size(); ++i) {
    const Article &article = m_filteredArticles[i];
    QListWidgetItem *item = new QListWidgetItem();
    item->setText(QString("%1\n%2").arg(article.title, article.summary));
    item->setData(Qt::UserRole, i);
    m_articlesList->addItem(item);
  }
}

void AwarenessWidget::onBackToListClicked() {
  QStackedWidget *stack =
      m_articlesContainer->findChild<QStackedWidget *>("articlesStack");
  if (stack) {
    stack->setCurrentIndex(0);
  }
}

void AwarenessWidget::showArticleContent(const QString &title,
                                         const QString &content) {
  m_articleTitle->setText(title);

  QString styledContent = R"(
        <style>
            body { font-family: -apple-system, BlinkMacSystemFont, 'Segoe UI', Roboto, sans-serif; line-height: 1.8; color: #2d3748; }
            h2 { color: #667eea; font-size: 22px; margin-bottom: 15px; }
            h3 { color: #4a5568; font-size: 16px; margin-top: 20px; margin-bottom: 10px; }
            h4 { color: #718096; font-size: 14px; margin-top: 15px; margin-bottom: 8px; }
            ul, ol { margin-left: 20px; margin-bottom: 15px; }
            li { margin-bottom: 8px; }
            p { margin-bottom: 15px; }
            strong { color: #2d3748; }
        </style>
    )" + content;

  m_articleContent->setHtml(styledContent);

  QStackedWidget *stack =
      m_articlesContainer->findChild<QStackedWidget *>("articlesStack");
  if (stack) {
    stack->setCurrentIndex(1);
  }
}
