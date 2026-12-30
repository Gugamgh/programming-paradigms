#include "six-degrees.h"

#include <queue>
#include <set>

using namespace std;

Path FindShortestPath(const IMDB& db, const string& source,
                      const string& target) {
                        queue<Path> q;
                        set<string> visitedActors;
                        set<Film> visitedMovies;

                        q.push(Path(source));

                        while (!q.empty()) {
                          Path currPath = q.front(); q.pop();

                          if (currPath.getLength() >= 6) break;

                          vector<Film> films;
                          db.getCredits(currPath.getLastPlayer(), films);

                          for (const Film& film : films) {
                            if (visitedMovies.count(film)) continue;
                            visitedMovies.insert(film);

                            vector<string> cast;
                            db.getCast(film, cast);

                            for (const string& actor : cast) {
                              if (visitedActors.count(actor)) continue;
                              visitedActors.insert(actor);

                              Path newPath = currPath;
                              newPath.addConnection(film, actor);

                              if (actor == target) return newPath;
                              q.push(newPath);
                            }
                          }

                        }

                        return Path(source);
}
