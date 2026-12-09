#include "text.h"
#include "macros.h"
#include <cstring>
#include <exception>

_JD_BEGIN

using size_type = size_t;

/*
	Constructors
*/

Text::Text() {
	_setCapacity(0);
	_setLength(0);
}

Text::Text(const Text & other)  {
	_append(other._str, other._str_len);
}

Text::Text(const Text & other, size_type pos, size_t len) {
	append(other._str, pos, len);
}

Text::Text(Text && other) {
	*this = std::move(other);
}

Text::Text(const char * copy) {
	_append(copy);
}

Text::Text(const char * s, size_t n) {
	append(s, 0, n);
}

Text::Text(size_t n, char c) {
	append(n, c);
}

Text::Text(const Text::const_iterator first, const Text::const_iterator second) {
	append(first, second);
}

/*
	Equality operator overload
*/

Text & Text::operator= (const Text & other) {
	if (this != &other) {
		_setLength(0);
		_append(other._str, other._str_len);
	}
	return *this;
}

Text & Text::operator = (Text && other) {
	if (this != &other) {
		safe_delete(_str);
		_str = other._str;
		_str_len = other._str_len;
		_str_cap = other._str_cap;
		other._str = nullptr;
		other._str_len = 0;
		other._str_cap = 0;
	}
	return *this;
}

/*
	Destructor
*/

Text::~Text() {
	safe_delete(_str);
	_str_len = 0;
	_str_cap = 0;
	_increaseBy = 0;
}

/*
	Comparision Operators
*/

bool operator == (const Text & lhs, const Text & rhs) {
	return lhs._compare(rhs) == 0;
}

bool operator != (const Text & lhs, const Text & rhs) {
	return lhs._compare(rhs) != 0;
}

bool operator < (const Text & lhs, const Text & rhs) {
	return lhs._compare(rhs) < 0;
}

bool operator > (const Text & lhs, const Text & rhs) {
	return lhs._compare(rhs) > 0;
}

bool operator <= (const Text & lhs, const Text & rhs) {
	return lhs._compare(rhs) <= 0;
}

bool operator >= (const Text & lhs, const Text & rhs) {
	return lhs._compare(rhs) >= 0;
}

// private helper comparision operators functions

int Text::_compare(const Text & rhs) const {

	if (_str_len < rhs._str_len)
		return 1;
	else if (_str_len > rhs._str_len)
		return -1;

	return strcmp(_str, rhs._str);
}

/*
	Element access
*/

const char & Text::operator [] (size_type i) const {
	return *(_str + i);
}

char & Text::operator [] (size_type i) {
	return *(_str + i);
}

const char & Text::at(size_type i) const {
	if (i < 0 || _str_len <= i)
		throw;
	return operator[](i);
}

char & Text::at(size_type i) {
	if (i < 0 || _str_len <= i)
		throw;
	return operator[](i);
}

const char & Text::front() const {
	return operator[](0);
}

char & Text::front() {
	return operator[](0);
}

const char & Text::back() const {
	return operator[](_str_len - 1);
}

char & Text::back() {
	return operator[](_str_len - 1);
}

/*
	Modifiers
*/

// operator +=

Text & Text::operator += (const Text & s) {
	_append(s._str, s._str_len);
	return *this;
}

Text & Text::operator += (const char * s) {
	_append(s);
	return *this;
}

Text & Text::operator += (char c) {
	_append(&c, 1);
	return *this;
}

// append

Text & Text::append(const Text & other)
{
	_append(other._str, other._str_len);
	return *this;
}

Text & Text::append(const Text & other, size_type subpos, size_t sublen)
{
	sublen = _getLength(other, subpos, sublen);
	char * buffer = nullptr;
	_substr(buffer, other._str, subpos, sublen);
	_append(buffer, sublen);
	safe_delete(buffer);
	return *this;
}

Text & Text::append(const char * other)
{
	_append(other);
	return *this;
}

Text & Text::append(const char * s, size_t n)
{
	char * buffer = nullptr;
	_substr(buffer, s, 0, n);
	_append(buffer, n);
	safe_delete(buffer);
	return *this;
}

Text & Text::append(size_type n, char c)
{
	char * buffer = nullptr;
	_alloc_cText(buffer, n, c);
	_append(buffer, n);
	safe_delete(buffer);
	return *this;
}

Text & Text::append(const Text::const_iterator first, const Text::const_iterator second)
{
	const size_t n = _getLength(first, second);
	if (n != 0) {	// if length is not zero then _append 
		char * buffer = nullptr;
		_alloc_cText(buffer, n, first, second);
		_append(buffer, n);
		safe_delete(buffer);
	}
	return *this;
}

// push_back

Text & Text::push_back(char c) {
	_append(&c, 1);
	return *this;
}

// insert

Text& Text::insert(size_type pos, const Text& other) {
	_insert_str(pos, other._str, other._str_len);
	return *this;
}

Text & Text::insert(size_type pos, const Text & other, size_type subpos, size_t sublen)
{
	sublen = _getLength(other, subpos, sublen);
	char * buffer = nullptr;
	_substr(buffer, other._str, subpos, sublen);
	_insert_str(pos, buffer, sublen);
	safe_delete(buffer);
	return *this;
}

Text& Text::insert(size_type pos, const char* other) {
	_insert_str(pos, other);
	return *this;
}

Text & Text::insert(size_type pos, const char * s, size_t n)
{
	char * buffer = nullptr;
	_substr(buffer, s, 0, n);
	_insert_str(pos, buffer, n);
	safe_delete(buffer);
	return *this;
}

Text & Text::insert(size_type pos, size_t n, char c)
{
	char * buffer = nullptr;
	_alloc_cText(buffer, n, c);
	_insert_str(pos, buffer, n);
	safe_delete(buffer);
	return *this;
}

void Text::insert(iterator p, size_t n, char c)
{
	char * buffer = nullptr;
	_alloc_cText(buffer, n, c);
	_insert_str(p.current.pos, buffer, n);
	safe_delete(buffer);
}

Text::iterator Text::insert(Text::iterator p, char c)
{
	_insert_str(p.current.pos, &c, 1);
	return p;
}

void Text::insert(Text::iterator p, const Text::const_iterator first, const Text::const_iterator second)
{
	const size_t n = _getLength(first, second);
	if (n == 0) 	// if length is zero then do nothing
		return;
	char * buffer = nullptr;
	_alloc_cText(buffer, n, first, second);
	_insert_str(p.current.pos, buffer, n);
	safe_delete(buffer);
}

// erase

Text& Text::erase(size_type pos, size_t len) { 	// sequence(1)
	_erase(pos, len);
	return *this;
}

Text::iterator Text::erase(Text::const_iterator p) { // character(2)
	_erase(p.current.pos, 1);
	return p.current;
}

Text::iterator Text::erase(Text::const_iterator first, Text::const_iterator last) { // range(3)
	_erase(first.current.pos, _getLength(first, last));
	return first.current;
}

// replace

Text& Text::replace(size_type pos, size_t len, const Text& other) {
	_replace(pos, len, other._str, other._str_len);
	return *this;
}

Text& Text::replace(Text::const_iterator i1, Text::const_iterator i2, const Text& other) {
	replace(i1.current.pos, _getLength(i1, i2), other._str, other._str_len);
	return *this;
}

Text& Text::replace(size_type pos, size_t len, const Text& other, size_type subpos, size_t sublen) {
	sublen = _getLength(other, subpos, sublen);
	char * buffer = nullptr;
	_substr(buffer, other._str, subpos, sublen);
	_replace(pos, len, buffer, strlen(buffer));
	safe_delete(buffer);
	return *this;
}

Text& Text::replace(size_type pos, size_t len, const char* s) {
	_replace(pos, len, s, strlen(s));
	return *this;
}

Text& Text::replace(const_iterator i1, const_iterator i2, const char* other) {
	_replace(i1.current.pos, _getLength(i1, i2), other, strlen(other));
	return *this;
}

Text& Text::replace(size_type pos, size_t len, const char* other, size_t n) {
	_replace(pos, len, other, n);
	return *this;
}

Text& Text::replace(const_iterator i1, const_iterator i2, const char* other, size_t n) {
	_replace(i1.current.pos, _getLength(i1, i2), other, n);
	return *this;
}

Text& Text::replace(size_type pos, size_t len, size_t n, char c) {
	char * buffer = nullptr;
	_alloc_cText(buffer, n, c);
	_replace(pos, len, buffer, n);
	safe_delete(buffer);
	return *this;
}

Text& Text::replace(const_iterator i1, const_iterator i2, size_type n, char c) {
	char * buffer = nullptr;
	_alloc_cText(buffer, n, c);
	_replace(i1.current.pos, _getLength(i1, i2), buffer, n);
	safe_delete(buffer);
	return *this;
}

// swap

void Text::swap(Text & other) {
	Text temp = std::move(*this);
	*this = std::move(other);
	other = std::move(temp);
}

// pop_back

Text & Text::pop_back() {
	_erase((end() - 1).current.pos, 1);
	return *this;
}

Text& Text::replace(Text::const_iterator i1, Text::const_iterator i2,
	Text::const_iterator first, Text::const_iterator second) {

	const size_t n = _getLength(first, second);
	char * buffer = nullptr;
	_alloc_cText(buffer, n, first, second);
	_replace(i1.current.pos, _getLength(i1, i2), buffer, n);
	safe_delete(buffer);
	return *this;
}

// private helper Text modifier functions

inline void Text::_append(const char * other) {
	return _append(other, strlen(other));
}

void Text::_append(const char * other, size_t n)
{
	if (!other || n == 0) // if other is null or size is 0 do nothing
		return;  
	_increaseCapacity(_str_len + n);
	size_type i = 0;
	for (; i < n; ++i)
		operator[](_str_len + i) = other[i];
	operator[](_str_len + i) = '\0';
	_setLength(_str_len + n);
}

void Text::_insert_str(size_type pos, const char * other) {
	if (other != nullptr)
		_insert_str(pos, other, strlen(other));
}

void Text::_insert_str(size_type pos, const char * other, size_t n)
{
	if (pos == _str_len) // if pos is _str_len then append
		return _append(other, n);

	if (pos > _str_len) {  // if pos is bigger than size then throw
		throw;

	}

	if (n == 0)	// if other is null or empty then do nothing
		return;

	_increaseCapacity(_str_len + n); // increase capacity to hold new length

	if (_str) {
		char * buffer = nullptr;
		_substr(buffer, _str, pos, _str_len);   // store third part of Text
		_clear_str(pos);  // Text contains only first part
		_append(other, n); // append second (new) part to Text
		_append(buffer, strlen(buffer)); // append thrid part to Text
		safe_delete(buffer); // freeMemory used
	}
	else
		_append(other, n); // cat other to _str
}

void Text::_substr(char * & buffer, const char * other, size_type pos, size_t len) const
{

	if (other == nullptr) {
		throw;
	}
	_alloc_cText(buffer, len);
	for (size_type i = 0; i < len; ++i)
		buffer[i] = other[pos + i];
}

void Text::_erase(size_type pos, size_t len)
{
	len = _getLength(*this, pos, len);
	for (size_t i = pos+ len; i < _str_len; ++i) 
		operator[](i - len) = operator[](i);
	_clear_str(_str_len - len); // only first part of Text
}

void Text::_replace(size_type pos, size_t len, const char * other, size_t n)
{
	len = _getLength(*this, pos, len);						  // get length
	char * buffer = nullptr;
	_substr(buffer, _str, pos + len, _str_len);   // store third part of Text
	_clear_str(pos);     									  // first part of Text
	char * replace_buffer = nullptr;
	_substr(replace_buffer, other, 0, n);				  // store second part of Text 
	_append(replace_buffer);									  // append second part of Text
	_append(buffer); 									  // append third part of Text
	// free memory 
	safe_delete(replace_buffer);
	safe_delete(buffer);
}

size_t Text::_getLength(const Text & str, size_type pos, size_t len) const {
	if (len == npos)
		len = _str_len - pos;

	if (pos + len > str._str_len) {
		throw;	
	}
	return len;
}

/*
	Text Operations
*/

// c_Text

const char * Text::c_str() const {
	return _str;
}

// copy

size_t Text::copy(char* s, size_t len, size_type pos) const {
	if (!s)
		throw;
	len = _getLength(*this, pos, len);
	for (size_type i = 0; i < len; ++i)
		*(s + i) = operator[](pos + i);
	return len;
}

// find

size_t Text::find(const Text& other, size_type pos) const { //Text(1)
	return _find(other._str, other._str_len, pos);
}

size_t Text::find(const char* s, size_type pos) const { // c - Text(2)
	return _find(s, strlen(s), pos);
}

size_t Text::find(const char* s, size_type pos, size_type n) const { // buffer(3)
	return _find(s, n, pos);
}

size_t Text::find(char c, size_type pos) const { // character(4)
	return _find(&c, 1, pos);
}

// reverse find

size_t Text::rfind(const Text& other, size_type pos) const { // Text(1)
	return _rfind(other._str, other._str_len, pos);
}

size_t Text::rfind(const char* s, size_type pos) const { // c - Text(2)
	return  _rfind(s, strlen(s), pos);
}

size_t Text::rfind(const char* s, size_type pos, size_t n) const { // buffer(3)
	return _rfind(s, n, pos);
}

size_t Text::rfind(char c, size_type pos) const { // character(4)
	return _rfind(&c, 1, pos);
}

// find_first_of 

size_t Text::find_first_of(const Text& other, size_type pos) const { // Text(1)
	return _find_first_of(other._str, other._str_len, pos, true);
}

size_t Text::find_first_of(const char* other, size_type pos) const { // c - Text(2)
	return _find_first_of(other, strlen(other), pos, true);
}

size_t Text::find_first_of(const char* other, size_type pos, size_t n) const { // buffer(3)
	return _find_first_of(other, n, pos, true);
}

size_t Text::find_first_of(char c, size_type pos) const { // character(4)
	return _find_first_of(&c, 1, pos, true);
}

// find_last_of

size_t Text::find_last_of(const Text& other, size_type pos) const { // Text(1)
	return _find_last_of(other._str, other._str_len, pos, true);
}

size_t Text::find_last_of(const char* other, size_type pos) const { // c - Text(2)
	return _find_last_of(other, strlen(other), pos, true);
}

size_t Text::find_last_of(const char* other, size_type pos, size_t n) const { // buffer(3)
	return _find_last_of(other, n, pos, true);
}

size_t Text::find_last_of(char c, size_type pos) const { // character(4)
	return _find_last_of(&c, 1, pos, true);
}

// find_first_not_of

size_t Text::find_first_not_of(const Text& other, size_type pos) const { // Text(1)
	return _find_first_of(other._str, other._str_len, pos, false);
}

size_t Text::find_first_not_of(const char* other, size_type pos) const { // c - Text(2)
	return _find_first_of(other, strlen(other), pos, false);
}

size_t Text::find_first_not_of(const char* other, size_type pos, size_t n) const { // buffer(3)
	return _find_first_of(other, n, pos, false);
}

size_t Text::find_first_not_of(char c, size_type pos) const { // character(4)
	return _find_first_of(&c, 1, pos, false);
}

// find_last_not_of

size_t Text::find_last_not_of(const Text& other, size_type pos) const { // Text(1)
	return _find_last_of(other._str, other._str_len, pos, false);
}

size_t Text::find_last_not_of(const char* other, size_type pos) const { // c - Text(2)
	return _find_last_of(other, strlen(other), pos, false);
}

size_t Text::find_last_not_of(const char* other, size_type pos, size_t n) const { // buffer(3)
	return _find_last_of(other, n, pos, false);
}

size_t Text::find_last_not_of(char c, size_type pos) const { // character(4)
	return _find_last_of(&c, 1, pos, false);
}

// subText 

Text Text::substr(size_type pos, size_t len) const
{
	len = _getLength(*this, pos, len);
	char * buffer = nullptr;
	_substr(buffer, _str, pos, len);
	Text toReturn(buffer);
	safe_delete(buffer);
	return toReturn;
}

// private helper Text Operations functions

size_t Text::_find(const char * other, size_t len, size_type pos) const {
	size_t toReturn = npos;
	if (pos == npos)
		pos = _str_len - 1;
	for (; pos <= _str_len - len; ++pos)
		if (operator[](pos) == *other && _find_compare(other, len, pos)) {
			toReturn = pos;
			break;
		}
	return toReturn;
}

size_t Text::_rfind(const char * other, size_t len, size_type pos) const {
	size_t toReturn = npos;
	if (pos == npos || pos + len > _str_len + 1)
		pos = _str_len - len + 1;

	for (int i = pos; 0 <= i; --i)
		if (operator[](i) == *other  && _find_compare(other, len, i)) {
			toReturn = i;
			break;
		}
	return toReturn;
}

bool Text::_find_compare(const char * other, size_t len, size_type pos) const {
	for (size_type i = 1; i < len; ++i)
		if (operator[](pos + i) != *(other + i))
			return false;
	return true;
}

size_t Text::_find_first_of(const char * other, size_t len, size_type pos, bool isTrue) const {
	size_t toReturn = npos;
	if (pos == npos)
		pos = _str_len - 1;

	for (; pos < _str_len; ++pos)
		if (_find_of_compare(other, len, pos, isTrue)) {
			toReturn = pos;
			break;
		}
	return toReturn;
}

size_t Text::_find_last_of(const char * other, size_t len, size_type pos, bool isTrue) const {
	size_t toReturn = npos;
	if (pos == npos)
		pos = _str_len - 1;

	for (int i = pos; 0 <= i; --i)
		if (_find_of_compare(other, len, i, isTrue)) {
			toReturn = i;
			break;
		}
	return toReturn;
}

bool Text::_find_of_compare(const char *other, size_t len, size_type pos, bool isTrue) const {
	for (size_type i = 0; i < len; ++i)
		if (operator[](pos) == *(other + i))
			return isTrue;                  // isTrue ? true : false;
	return !isTrue;                              //  isTrue ? false : true;
}

/*
	Data Management
*/

size_t Text::length() const {
	return _str_len;
}

inline size_t Text::size() const {
	return length();
}

size_t Text::max_size() const {
	return Text::npos -1;
}

void Text::resize(size_t n) {
	if (_str_len == n) return; // length  already allocated
	if (_str_len < n) {
		_setLength(n);
		return;
	}
	_clear_str(n); // clear Text from n onwards
}

void Text::resize(size_type n, char c) {
	if (_str_len == n) return; // length  already allocated
	if (_str_len < n) {
		size_type pos = _str_len;
		_setLength(n);
		_fill_str(_str, _str_len, pos, c);
		return;
	}
	_clear_str(n); // clear Text from n onwards
}

size_t Text::capacity() const {
	return _str_cap;
}

void Text::reserve(size_t n) {
	if (_str_cap == n) return;
	if (_str_cap < n) {
		_setCapacity(n);
		return;
	}
	// reduce size only if capacity is twice the size of length
	if (_str_cap / 2 > _str_len) {
		_decreaseCapacity(_str_cap / 2);
	}
}

void Text::clear() {
	_clear_str(0);
}

bool Text::empty() const {
	return _str_len ? false : true;
}

void Text::shrink_to_fit() {
	_decreaseCapacity(_str_len);
}

// private data management functions

void Text::_setLength(const size_t len) {
	if (_str_len > len)  // space already allocated
		_clear_str(len);
	else if (_str_cap < len)  // length is greater than capacity 
		_increaseCapacity(len); 	    // allocate memory, increase capacity       
	_str_len = len;
}

void Text::_setCapacity(const size_t cap) {
	if (_str_cap == cap && _str) // capacity set already
		return;
	if (cap < _str_len) // capacity less than length
		return;
	_str_cap = cap; // set capacity 

	char * buffer = _str;	 // store _str
	_str = nullptr; // set str nullptr
	_alloc_cText(_str, _str_cap); // allocate memory
	if (buffer) { // if temp_str is not null then strcpy
		for (size_type i = 0; i < _str_len; ++i)
			operator[](i) = buffer[i];
		operator[](_str_len) = '\0';
	}
	safe_delete(buffer);
}

void Text::_increaseCapacity(const size_t n) {
	if (_str_cap > n && _str)
		return;
	// Increase Capacity Calculation
	size_t cap = _str_cap;
	while (cap <= n)
		cap += _increaseBy;
	_increaseBy++;

	_setCapacity(cap); // increase Capacity
}

void Text::_decreaseCapacity(const size_t cap) {
	if (_str_cap < cap)
		return; // if capacity greater than current capacity then do nothing
	// Algrorith to decrease increase by 
	if (_increaseBy > 15)
		--_increaseBy;
	_setCapacity(cap);
}

void Text::_alloc_cText(char * &buffer,  const size_t n)  const
{
	if (buffer)
		throw;
	buffer = new char[n + 1]();
}

void Text::_alloc_cText(char * &buffer, const size_t n, char c) const
{
	 _alloc_cText(buffer, n);
	_fill_str(buffer, n, 0, c);
}

void Text::_alloc_cText(char * &buffer, const size_t n, const Text::const_iterator i1, const Text::const_iterator i2) const {
	_alloc_cText(buffer, n);
	Text::const_iterator begin = i1;
	for (size_type i = 0; i < n; ++i)
		buffer[i] = *begin++;
}

void Text::_fill_str(char * other, const size_t len, const size_type pos, char c) const
{
	size_type begin = pos;
	while (begin != len)
		other[begin++] = c;
	other[begin] = '\0';
}

void Text::_clear_str(const size_type pos) {
	_fill_str(_str, _str_len, pos, '\0');
	_str_len = pos;
}

/*
	Text iterator
*/

Text::iterator Text::begin() {
	return _ibegin();
}

Text::const_iterator Text::begin() const {
	return _ibegin();
}

Text::iterator Text::end() {
	return _end();
}

Text::const_iterator Text::end() const {
	return _end();
}

Text::const_iterator Text::cbegin() const {
	return _ibegin();
}

Text::const_iterator Text::cend() const {
	return _end();
}

// Not tested -> currently private

Text::reverse_iterator Text::rbegin() {
	return _rbegin();
}
Text::const_reverse_iterator Text::rbegin() const {
	return _rbegin();
}

Text::reverse_iterator Text::rend() {
	return _end();
}

Text::const_reverse_iterator Text::rend() const {
	return _end();
}

Text::const_reverse_iterator Text::crbegin() const {
	return _rbegin();
}

Text::const_reverse_iterator Text::crend() const {
	return _end();
}

// private Text iterator 

inline Text::Text_iterator_type Text::_ibegin() const {
	return Text_iterator_type(_str, &_str_len, 0);
}

inline Text::Text_iterator_type Text::_end() const {
	return Text_iterator_type(_str, &_str_len, _str_len);
}

inline Text::Text_iterator_type Text::_rbegin() const {
	return Text_iterator_type(_str, &_str_len, _str_len-1);
}

size_t Text::_getLength(const Text::const_iterator first, const Text::const_iterator second) {
	if (first.current.first != second.current.first) {
		throw;
	}
	if (first.current.pos > second.current.pos) {
		throw;
	}
	return second.current.pos - first.current.pos;
}

/*
	const_iterator
*/

Text::const_iterator::const_iterator() {}

Text::const_iterator::const_iterator(Text_iterator_type p) : current(p) {}

const char & Text::const_iterator::operator[](int i) const
{
	return _randomAccess(i);
}

const char & Text::const_iterator::operator* () const {
	return retrieve();
}

Text::const_iterator& Text::const_iterator::operator++ () {
	_increment();
	return *this;
}

Text::const_iterator Text::const_iterator::operator++ (int) {
	const_iterator old = *this;
	_increment();
	return old;
}

Text::const_iterator & Text::const_iterator::operator-- () {
	_decrement();
	return *this;
}

Text::const_iterator Text::const_iterator::operator-- (int) {
	const_iterator old = *this;
	_decrement();
	return old;
}

bool Text::const_iterator::operator == (const Text::const_iterator & rhs) const {
	return current.first == rhs.current.first && current.pos == rhs.current.pos;
}

bool Text::const_iterator::operator != (const Text::const_iterator & rhs) const {
	return !(*this == rhs);
}

Text::const_iterator Text::const_iterator::operator+ (size_type i) {
	const_iterator toReturn;
	_add(toReturn, i);
	return toReturn;
}

Text::const_iterator Text::const_iterator::operator- (size_type i) {
	const_iterator toReturn;
	_subtract(toReturn, i);
	return toReturn;
}

// protected const_iterator function 

char & Text::const_iterator::retrieve() const {
	return *(current.first + current.pos);
}

void Text::const_iterator::_increment() {
	if (current.pos > *current.size) {
		throw;	
	}
	++current.pos;
}

void Text::const_iterator::_decrement() {
	if (current.pos == 0) {
		throw;
	}
	--current.pos;
}

char& Text::const_iterator::_randomAccess(size_type i) const
{
	if (i < 0 || i >= *current.size) {
		throw;
	}
	return *(current.first + i);
}

void Text::const_iterator::_add(const_iterator & toReturn, size_type i) {
	if (current.pos + i > *current.size) { // beyond end
		throw;
	}
	toReturn = *this;
	toReturn.current.pos += i;
}

void Text::const_iterator::_subtract(const_iterator& toReturn, size_type i) {
	if (current.pos < i) { // if pos will be less than zero
		throw;
	}
	toReturn = *this;
	toReturn.current.pos -= i;
}

/*
	iterator
*/

Text::iterator::iterator() : _myBase() {}

Text::iterator::iterator(Text_iterator_type p) : _myBase(p) {}

char & Text::iterator::operator[](int i)
{
	return _myBase::_randomAccess(i);
}

const char & Text::iterator::operator[](int i) const
{
	return _myBase::operator[](i);
}

char & Text::iterator::operator* () {
	return _myBase::retrieve();
}

const char & Text::iterator::operator* () const {
	return _myBase::operator*();
}

Text::iterator& Text::iterator::operator++ () {
	_myBase::_increment();
	return *this;
}

Text::iterator Text::iterator::operator++ (int) {
	iterator old = *this;
	_myBase::_increment();
	return old;
}

Text::iterator & Text::iterator::operator-- () {
	_myBase::_decrement();
	return *this;
}

Text::iterator Text::iterator::operator-- (int) {
	iterator old = *this;
	_myBase::_decrement();
	return old;
}

Text::iterator Text::iterator::operator+ (size_type i) {
	iterator toReturn;
	_add(toReturn, i);
	return toReturn;
}

Text::iterator Text::iterator::operator- (size_type i) {
	iterator toReturn;
	_subtract(toReturn, i);
	return toReturn;
}

/*
	const_reverse_iterator Private
*/

Text::const_reverse_iterator::const_reverse_iterator() : _myBase() {}

Text::const_reverse_iterator::const_reverse_iterator(Text_iterator_type p) : _myBase(p) {}

const char & Text::const_reverse_iterator::operator[](int i) const
{
	return _myBase::operator[](i);
}

const char & Text::const_reverse_iterator::operator* () const {
	return _myBase::operator*();
}

Text::const_reverse_iterator& Text::const_reverse_iterator::operator++ () {
	_increment();
	return *this;
}

Text::const_reverse_iterator Text::const_reverse_iterator::operator++ (int) {
	const_reverse_iterator old = *this;
	_increment();
	return old;
}

Text::const_reverse_iterator & Text::const_reverse_iterator::operator-- () {
	_decrement();
	return *this;
}

Text::const_reverse_iterator Text::const_reverse_iterator::operator-- (int) {
	const_reverse_iterator old = *this;
	_decrement();
	return old;
}

Text::const_reverse_iterator Text::const_reverse_iterator::operator+ (size_type i) {
	const_reverse_iterator toReturn;
	_add(toReturn, i);
	return toReturn;
}

Text::const_reverse_iterator Text::const_reverse_iterator::operator- (size_type i) {
	const_reverse_iterator toReturn;
	_subtract(toReturn, i);
	return toReturn;
}

// protected functions

void Text::const_reverse_iterator::_increment() {
	if (_myBase::current.pos == 0) {
		_myBase::current.pos = *_myBase::current.size;
		return;
	}
	else if (current.pos == *current.size) {
		throw;
	}
	_myBase::_decrement();
}

void Text::const_reverse_iterator::_decrement() {
	if (current.pos == *_myBase::current.size) {
		_myBase::current.pos = 0;
		return;
	}
	if (current.pos + 1 == *_myBase::current.size) {
		throw;
	}
	_myBase::_increment();
}

void Text::const_reverse_iterator::_add(const_reverse_iterator & toReturn, size_type i) {
	if (current.pos == *_myBase::current.size && !i) { // at the end and i not equal to 0
		throw;
	} 
	if (current.pos == i - 1) { // reached end 
		_myBase::current.pos = *_myBase::current.size;
		return;
	}
	else if (current.pos < i -1) // moved past end
		throw;

	toReturn = *this;
	toReturn.current.pos -= i;
}

void Text::const_reverse_iterator::_subtract(const_reverse_iterator& toReturn, size_type i) {
	if (*_myBase::current.size <= _myBase::current.pos + i) // moved past reverse first element 
		throw;

	toReturn = *this;
	toReturn.current.pos += i;
}

/*
	Reverse iterator
*/

Text::reverse_iterator::reverse_iterator() : _myBase() {}

Text::reverse_iterator::reverse_iterator(Text_iterator_type p) : _myBase(p) {}

char & Text::reverse_iterator::operator[](int i)
{
	return _myBase::_randomAccess(i);
}

const char & Text::reverse_iterator::operator[](int i) const
{
	return _myBase::operator[](i);
}

char & Text::reverse_iterator::operator* () {
	return _myBase::retrieve();
}

const char & Text::reverse_iterator::operator* () const {
	return _myBase::operator*();
}

Text::reverse_iterator& Text::reverse_iterator::operator++ () {
	_myBase::_increment();
	return *this;
}

Text::reverse_iterator Text::reverse_iterator::operator++ (int) {
	reverse_iterator old = *this;
	_myBase::_increment();
	return old;
}

Text::reverse_iterator & Text::reverse_iterator::operator-- () {
	_myBase::_decrement();
	return *this;
}

Text::reverse_iterator Text::reverse_iterator::operator-- (int) {
	reverse_iterator old = *this;
	_myBase::_decrement();
	return old;
}

Text::reverse_iterator Text::reverse_iterator::operator+ (size_type i) {
	reverse_iterator toReturn;
	_myBase::_add(toReturn, i);
	return toReturn;
}

Text::reverse_iterator Text::reverse_iterator::operator- (size_type i) {
	reverse_iterator toReturn;
	_myBase::_subtract(toReturn, i);
	return toReturn;
}

/*
	Non Member Function
*/

void swap(Text& x, Text& y) {
	x.swap(y);
}

Text operator+ (const Text& lhs, const Text& rhs) {
	Text toReturn = lhs;
	toReturn += rhs;
	return toReturn;
}

Text operator+ (const Text& lhs, const char*   rhs) {
	Text toReturn = lhs;
	toReturn += rhs;
	return toReturn;
}

Text operator+ (const char*   lhs, const Text& rhs) {
	Text toReturn = lhs;
	toReturn += rhs;
	return toReturn;
}

Text operator+ (const Text& lhs, char rhs) {
	Text toReturn = lhs;
	toReturn += rhs;
	return toReturn;
}

Text operator+ (char lhs, const Text& rhs) {
	Text toReturn = rhs;
	toReturn += lhs;
	return toReturn;
}

std::ostream& operator<< (std::ostream& os, const _JD Text& str) {
	for (size_t i = 0; i < str.length(); ++i)
		os << str[i];
	return os;
}

std::istream& operator>> (std::istream& is, _JD Text& str) {
	str.clear();
	char c;
	do {
		c = is.get();
		if (c == '\n' || c == ' ')
			break;
		str.push_back(c);
	} while (true);

	return is;
}

std::istream& getline(std::istream& is, _JD Text& str, char delim) {
	str.clear();
	char c;
	do {
		c = is.get();
		if (c == delim)
			break;
		str.push_back(c);
	} while (true);
	return is;
}

std::istream& getline(std::istream& is, _JD Text& str) {
	return _JD getline(is, str, '\n');
}

_JD_END

using namespace std;
int main(){
	Text t;
	cout << "asdfasdf" ;

	return 0;
}