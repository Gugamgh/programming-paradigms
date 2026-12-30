#include "imdb.h"
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

const char* const IMDB::kActorFileName = "actordata";
const char* const IMDB::kMovieFileName = "moviedata";

namespace {
struct ActorKey {
  const char* name;
  const void* base;
};

struct MovieKey {
  const char* title;
  int year;
  const void* base;
};

int CompareActor(const void* keyPtr, const void* elemPtr) {
  const ActorKey* key = (const ActorKey*)keyPtr;
  int offset = *(const int*)elemPtr;
  const char* candidate = (const char*)key->base + offset;
  return strcmp(key->name, candidate);
}

int CompareMovie(const void* keyPtr, const void* elemPtr) {
  const MovieKey* key = (const MovieKey*)keyPtr;
  int offset = *(const int*)elemPtr;
  const char* candidate = (const char*)key->base + offset;

  int cmp = strcmp(key->title, candidate);
  if (cmp != 0) {
    return cmp;
  }
  unsigned char year = candidate[strlen(candidate) + 1];
  return key->year - (1900 + year);
}

}

IMDB::IMDB(const std::string& directory)
    : actorFile(nullptr),
      movieFile(nullptr),
      actorInfo{-1, 0, nullptr},
      movieInfo{-1, 0, nullptr} {
  actorFile = acquireFileMap(directory + "/" + kActorFileName, actorInfo);
  movieFile = acquireFileMap(directory + "/" + kMovieFileName, movieInfo);
}

IMDB::~IMDB() {
  releaseFileMap(actorInfo);
  releaseFileMap(movieInfo);
}

bool IMDB::good() const {
  return actorFile != nullptr && movieFile != nullptr;
}

const void* IMDB::acquireFileMap(const std::string& fileName, fileInfo& info) {
  info = {-1, 0, nullptr};
  info.fd = open(fileName.c_str(), O_RDONLY);
  if (info.fd == -1) {
    return nullptr;
  }

  struct stat stats {};
  if (fstat(info.fd, &stats) == -1 || stats.st_size <= 0) {
    close(info.fd);
    info.fd = -1;
    return nullptr;
  }

  info.fileSize = static_cast<std::size_t>(stats.st_size);
  void* mapping =
      mmap(nullptr, info.fileSize, PROT_READ, MAP_PRIVATE, info.fd, 0);
  if (mapping == MAP_FAILED) {
    close(info.fd);
    info = {-1, 0, nullptr};
    return nullptr;
  }

  info.fileMap = mapping;
  return info.fileMap;
}

void IMDB::releaseFileMap(fileInfo& info) {
  if (info.fileMap != nullptr) {
    munmap(const_cast<void*>(info.fileMap), info.fileSize);
  }
  if (info.fd != -1) {
    close(info.fd);
  }
  info = {-1, 0, nullptr};
}

bool IMDB::getCredits(const std::string& player,
                      std::vector<Film>& films) const {
                        if (!good()) return false;
                        films.clear();

                        int n = *(const int*)actorFile;
                        const int* offsets = (const int*)actorFile + 1;

                        ActorKey key = {player.c_str(), actorFile};
                        const int* found = (const int*)bsearch(&key, offsets, n, sizeof(int), CompareActor);
                        if (found == nullptr) return false;

                        const char* actorData = (const char*)actorFile + *found;

                         int pos = strlen(actorData) + 1;
                         if (pos % 2 != 0) pos++;
                         
                         short m = *(const short*)(actorData + pos);
                         pos += 2;
                         if (pos % 4 != 0) pos += 2;
                         
                         const int* movieOffsets = (const int*)(actorData + pos);

                         for (int i = 0; i < m; i++) {
                          const char* movie = (const char*)movieFile + movieOffsets[i];
                          Film film;
                          film.title = movie;
                          film.year = 1900 + (unsigned char)movie[strlen(movie) + 1];
                          films.push_back(film);
                         }

                         return true;
}

bool IMDB::getCast(const Film& movie,
                   std::vector<std::string>& players) const {
                    if (!good()) return false;
                    players.clear();

                    int n = *(const int*)movieFile;
                    const int* offsets = (const int*)movieFile + 1;

                    MovieKey key = {movie.title.c_str(), movie.year, movieFile};
                    const int* found = (const int*)bsearch(&key, offsets, n, sizeof(int), CompareMovie);
                    if (found == nullptr) return false;

                    const char* movieData = (const char*)movieFile + *found;
                    int pos = strlen(movieData) + 1;
                    pos++;
                    if (pos % 2 != 0) pos++;

                    short m = *(const short*)(movieData + pos);
                    pos += 2;
                    if (pos % 4 != 0) pos += 2;

                    const int* actorOffsets = (const int*)(movieData + pos);

                    for (int i = 0; i < m; i++) {
                        const char* actor = (const char*)actorFile + actorOffsets[i];
                        players.push_back(std::string(actor));
                    }

                    return true;
}
