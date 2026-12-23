#include "ai/best_move.h"

#include <algorithm>
#include <cstdlib>
#include <random>
#include <vector>

#include "ai/evaluation.h"
#include "core/move_generation.h"
#include "core/outcome.h"

namespace chess2d {
namespace {

using std::chrono::steady_clock;

// Larger than any other score. Checkmate counts as this, minus the number of
// moves until then, so that the fastest one is the best.
constexpr int kMate = 1'000'000;
constexpr int kInfinity = 2 * kMate;
// A score beyond this means that checkmate can be forced.
constexpr int kForcedMate = kMate - 1000;

constexpr int kDraw = 0;

// Looking at the clock takes time too, so do it only once in so many positions.
constexpr int kPositionsPerCheck = 256;

struct RankedMove {
  Move move;
  int score;
};

void SortBestFirst(std::vector<RankedMove>& ranked) {
  std::stable_sort(ranked.begin(), ranked.end(),
                   [](const RankedMove& a, const RankedMove& b) {
                     return a.score > b.score;
                   });
}

// Returns the moves in the same order, without their scores.
std::vector<Move> MovesOf(const std::vector<RankedMove>& ranked) {
  std::vector<Move> moves;
  moves.reserve(ranked.size());
  for (const RankedMove& entry : ranked) moves.push_back(entry.move);
  return moves;
}

bool IsCaptureOrPromotion(const Position& position, const Move& move) {
  return move.promotion || position.CaptureSquare(move);
}

// Guesses how promising a move is. A pawn that takes a queen comes first.
int Promise(const Position& position, const Move& move) {
  int promise = move.promotion ? SearchValue(*move.promotion) : 0;
  if (const std::optional<Square> square = position.CaptureSquare(move)) {
    // The victim counts more than the attacker.
    promise += 10 * SearchValue(position.PieceAt(*square)->type) -
               SearchValue(position.PieceAt(move.from)->type);
  }
  return promise;
}

// Returns the moves with the most promising first. Alpha-beta skips more that
// way.
std::vector<Move> ByPromise(const Position& position,
                            const std::vector<Move>& moves) {
  std::vector<RankedMove> ranked;
  ranked.reserve(moves.size());
  for (const Move& move : moves) {
    ranked.push_back({move, Promise(position, move)});
  }
  SortBestFirst(ranked);
  return MovesOf(ranked);
}

// One search for the best move. It tries every move, every answer to it and so
// on, assuming that both sides play well. This is called minimax.
//
// Scores are always from the view of the side to move, so a position is worth
// the opposite of what it is worth to the opponent. The search skips moves that
// cannot matter ("alpha-beta"): `alpha` is what the side to move already has
// for certain, and `beta` is the most that the opponent will allow.
class Search {
 public:
  Search(const Game& game, const SearchLimits& limits,
         const std::stop_token& stop)
      : root_(game.position()),
        limits_(limits),
        stop_(stop),
        start_(steady_clock::now()) {
    for (const Position& position : game.positions()) {
      line_.push_back(&position);
    }
  }

  std::optional<Move> Run() {
    std::vector<Move> moves = ByPromise(root_, LegalMoves(root_));
    if (moves.empty()) return std::nullopt;

    Move best = moves.front();
    if (moves.size() == 1) return best;
    // Look one move further each time. There is always an answer when time runs
    // out, and trying the best move of the last round first saves more time
    // than the repeated work costs.
    for (int depth = 1; depth <= limits_.depth; ++depth) {
      const std::vector<RankedMove> ranked = Rank(moves, depth);
      if (is_stopped_) break;
      best = Choose(ranked);
      moves = MovesOf(ranked);
      if (std::abs(ranked.front().score) > kForcedMate) break;
    }
    return best;
  }

 private:
  // Returns the moves with their scores, the best first. Scores of moves that
  // are too bad to be chosen are not exact.
  std::vector<RankedMove> Rank(const std::vector<Move>& moves, int depth) {
    std::vector<RankedMove> ranked;
    ranked.reserve(moves.size());
    int best = -kInfinity;
    for (const Move& move : moves) {
      const int alpha = best - limits_.tolerance - 1;
      const int score =
          -ScoreAfter(root_, move, depth - 1, 1, -kInfinity, -alpha);
      ranked.push_back({move, score});
      best = std::max(best, score);
    }
    SortBestFirst(ranked);
    return ranked;
  }

  // Picks one of the moves that are good enough. The best comes first.
  Move Choose(const std::vector<RankedMove>& ranked) {
    const int best = ranked.front().score;
    // Never play around with a checkmate.
    if (std::abs(best) > kForcedMate) return ranked.front().move;

    const auto end = std::find_if(
        ranked.begin(), ranked.end(), [&](const RankedMove& entry) {
          return entry.score < best - limits_.tolerance;
        });
    const auto count = static_cast<std::uint32_t>(end - ranked.begin());
    return ranked[random_() % count].move;
  }

  // Returns the score after a move, from the view of the opponent.
  int ScoreAfter(const Position& position, const Move& move, int depth,
                 int distance, int alpha, int beta) {
    const Position after = position.After(move);
    if (IsRepetition(after)) return kDraw;
    line_.push_back(&after);
    const int score = Score(after, depth, distance, alpha, beta);
    line_.pop_back();
    return score;
  }

  // `depth` is how many moves are left to look ahead, and `distance` how many
  // moves this position is away from the real one.
  int Score(const Position& position, int depth, int distance, int alpha,
            int beta) {
    if (ShouldStop()) return kDraw;  // Run() ignores this round.

    std::vector<Move> moves = LegalMoves(position);
    const Outcome outcome = OutcomeWithoutHistory(position, moves);
    if (outcome == Outcome::kCheckmate) return distance - kMate;
    if (outcome != Outcome::kOngoing) return kDraw;

    int best = -kInfinity;
    if (depth <= 0) {
      // Stopping in the middle of an exchange would count a piece that is
      // about to be taken back. So look on, but only at captures, and allow
      // the side to move to decline them.
      best = Evaluate(position);
      if (best >= beta) return best;
      alpha = std::max(alpha, best);
      std::erase_if(moves, [&](const Move& move) {
        return !IsCaptureOrPromotion(position, move);
      });
    }
    for (const Move& move : ByPromise(position, moves)) {
      const int score =
          -ScoreAfter(position, move, depth - 1, distance + 1, -beta, -alpha);
      best = std::max(best, score);
      alpha = std::max(alpha, best);
      // The opponent would never let it come to this.
      if (alpha >= beta) break;
    }
    return best;
  }

  // Reports whether this position was there before. Going round in circles
  // leads to a draw, so the first repetition already counts as one.
  bool IsRepetition(const Position& position) const {
    // After a capture or a pawn move nothing earlier can come back.
    const std::size_t reach = std::min(
        line_.size(), static_cast<std::size_t>(position.halfmove_clock()));
    return std::any_of(line_.rbegin(),
                       line_.rbegin() + static_cast<std::ptrdiff_t>(reach),
                       [&](const Position* earlier) {
                         return IsSameForRepetition(*earlier, position);
                       });
  }

  bool ShouldStop() {
    if (is_stopped_) return true;
    if (++positions_ % kPositionsPerCheck != 0) return false;
    is_stopped_ = limits_.time && steady_clock::now() - start_ >= *limits_.time;
    is_stopped_ = is_stopped_ || stop_.stop_requested();
    return is_stopped_;
  }

  const Position& root_;
  const SearchLimits& limits_;
  const std::stop_token& stop_;
  const steady_clock::time_point start_;

  // Every position of the game and of the moves being tried, oldest first.
  std::vector<const Position*> line_;
  std::mt19937 random_{limits_.seed};
  std::int64_t positions_ = 0;
  bool is_stopped_ = false;
};

}  // namespace

std::optional<Move> BestMove(const Game& game, const SearchLimits& limits,
                             const std::stop_token& stop) {
  return Search(game, limits, stop).Run();
}

}  // namespace chess2d
