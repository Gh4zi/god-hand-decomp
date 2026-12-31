/* The C++ library: the output to a stream, as far as the game uses it. */
#ifndef _IOSTREAM_H
#define _IOSTREAM_H

extern "C++" {

class ostream {
public:
    ostream &operator<<(const char *s);
    ostream &operator<<(ostream &(*func)(ostream &)) { return (*func)(*this); }
};

class _IO_ostream_withassign : public ostream {};

extern _IO_ostream_withassign cerr;

ostream &endl(ostream &outs);

} // extern "C++"

#endif
