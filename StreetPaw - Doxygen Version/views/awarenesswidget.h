#ifndef AWARENESSWIDGET_H
#define AWARENESSWIDGET_H

#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QListWidget>
#include <QPushButton>
#include <QTabWidget>
#include <QTextBrowser>
#include <QWidget>

/**
 * @brief Widget for educational content.
 *
 * Displays articles and tips to raise awareness about animal care.
 */
class AwarenessWidget : public QWidget {
  Q_OBJECT

public:
  /**
   * @brief Constructs the AwarenessWidget.
   * @param parent The parent widget.
   */
  explicit AwarenessWidget(QWidget *parent = nullptr);
  ~AwarenessWidget() = default;

private slots:
  void onCategorySelected(int index);
  void onArticleClicked(QListWidgetItem *item);
  void onSearchTextChanged(const QString &text);
  void onBackToListClicked();

private:
  void setupUI();
  void setupStyles();
  void setupConnections();
  void loadArticles();
  void showArticleContent(const QString &title, const QString &content);

  struct Article {
    QString title;
    QString category;
    QString summary;
    QString content;
    QString icon;
  };

  // UI Components
  QTabWidget *m_tabWidget;
  QLineEdit *m_searchInput;

  // Articles Tab
  QWidget *m_articlesContainer;
  QWidget *m_listView;
  QWidget *m_detailView;
  QListWidget *m_articlesList;
  QTextBrowser *m_articleContent;
  QPushButton *m_backBtn;
  QLabel *m_articleTitle;

  // Tips Tab
  QListWidget *m_tipsList;

  // Emergency Tab
  QTextBrowser *m_emergencyInfo;

  // Data
  QList<Article> m_articles;
  QList<Article> m_filteredArticles;
};

#endif // AWARENESSWIDGET_H
