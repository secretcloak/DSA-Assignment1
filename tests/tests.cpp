// Small dependency-free checks. Each failure prints its line; the exit code is
// the number of failures.
#include <iostream>
#include <string>

#include "polynomial.h"
#include "texteditor.h"
#include "uno.h"

static int failures = 0;

#define CHECK_EQ(actual, expected)                                          \
    do {                                                                    \
        const auto a = (actual);                                            \
        const decltype(a) e = (expected);                                   \
        if (!(a == e)) {                                                    \
            std::cerr << __FILE__ << ":" << __LINE__ << ": got \"" << a     \
                      << "\", expected \"" << e << "\"\n";                  \
            ++failures;                                                     \
        }                                                                   \
    } while (0)

static void testPolynomial() {
    static Polynomial p, q, x2, zero;
    CHECK_EQ(zero.toString(), "0");

    p.insertTerm(3, 4);
    p.insertTerm(2, 2);
    p.insertTerm(-1, 1);
    p.insertTerm(5, 0);
    CHECK_EQ(p.toString(), "3x^4 + 2x^2 - x + 5");

    q.insertTerm(1, 4);
    q.insertTerm(1, 0);
    CHECK_EQ(p.add(q).toString(), "4x^4 + 2x^2 - x + 6");
    CHECK_EQ(p.derivative().toString(), "12x^3 + 4x - 1");

    x2.insertTerm(2, 1);
    CHECK_EQ(q.multiply(x2).toString(), "2x^5 + 2x");

    x2.insertTerm(-2, 1);  // terms that cancel disappear
    CHECK_EQ(x2.toString(), "0");
}

static void testTextEditor() {
    static TextEditor ed;
    CHECK_EQ(ed.getTextWithCursor(), "|");
    ed.deleteChar();  // nothing before the cursor: no effect
    CHECK_EQ(ed.getTextWithCursor(), "|");

    ed.insertChar('a');
    ed.insertChar('b');
    ed.moveLeft();
    ed.insertChar('c');
    CHECK_EQ(ed.getTextWithCursor(), "ac|b");

    ed.deleteChar();  // removes only 'c'; the text after the cursor stays
    CHECK_EQ(ed.getTextWithCursor(), "a|b");

    ed.moveLeft();
    ed.moveLeft();  // stops at the start
    CHECK_EQ(ed.getTextWithCursor(), "|ab");
    ed.moveRight();
    ed.moveRight();
    ed.moveRight();  // stops at the end
    CHECK_EQ(ed.getTextWithCursor(), "ab|");
}

static void testUno() {
    static UNOGame game(3);
    game.initialize();
    CHECK_EQ(game.isGameOver(), false);
    CHECK_EQ(game.getWinner(), -1);
    for (int i = 0; i < 10000 && !game.isGameOver(); ++i) game.playTurn();
    CHECK_EQ(game.isGameOver(), true);
    CHECK_EQ(game.getWinner() >= 0 && game.getWinner() < 3, true);
}

int main() {
    testPolynomial();
    testTextEditor();
    testUno();
    if (failures == 0) std::cout << "All checks passed\n";
    return failures;
}
