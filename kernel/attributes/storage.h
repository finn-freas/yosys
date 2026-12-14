#ifndef YOSYS_ATTRIBUTES_STORAGE_H
#define YOSYS_ATTRIBUTES_STORAGE_H

namespace RTLIL {
	inline constexpr IdString specialized_attributes[] = {ID::src};
}

struct RTLIL::Attributes
{
	using Dict = hashlib::dict<RTLIL::IdString, RTLIL::Const>;
	using iterator = Dict::iterator;
	using const_iterator = Dict::const_iterator;

	Attributes() = default;
	Attributes(const Attributes &) = default;
	Attributes(Attributes &&) = default;
	Attributes &operator=(Dict entries) { entries_ = std::move(entries); return *this; }

	RTLIL::Const &operator[](const RTLIL::IdString &id) { return entries_[id]; }
	RTLIL::Const &at(const RTLIL::IdString &id) { return entries_.at(id); }
	const RTLIL::Const &at(const RTLIL::IdString &id) const { return entries_.at(id); }
	const RTLIL::Const &at(const RTLIL::IdString &id, const RTLIL::Const &defval) const { return entries_.at(id, defval); }
	int count(const RTLIL::IdString &id) const { return entries_.count(id); }
	iterator find(const RTLIL::IdString &id) { return entries_.find(id); }
	const_iterator find(const RTLIL::IdString &id) const { return entries_.find(id); }
	int erase(const RTLIL::IdString &id) { return entries_.erase(id); }
	iterator erase(iterator it) { return entries_.erase(it); }
	template<typename... Args> auto emplace(Args &&...args) { return entries_.emplace(std::forward<Args>(args)...); }
	template<typename Entry> auto insert(Entry &&entry) { return entries_.insert(std::forward<Entry>(entry)); }

	iterator begin() { return entries_.begin(); }
	iterator end() { return entries_.end(); }
	const_iterator begin() const { return entries_.begin(); }
	const_iterator end() const { return entries_.end(); }
	auto rbegin() const { return entries_.rbegin(); }
	auto rend() const { return entries_.rend(); }
	bool empty() const { return entries_.empty(); }
	int size() const { return entries_.size(); }

private:
	friend struct AttrObject;
	friend struct PlainAttributeAccess;

	Attributes &operator=(const Attributes &) = default;
	Attributes &operator=(Attributes &&) = default;

	Dict entries_;
};

struct RTLIL::PlainAttributeAccess
{
	static Attributes::Dict &of(Attributes &attributes) { return attributes.entries_; }
	static const Attributes::Dict &of(const Attributes &attributes) { return attributes.entries_; }
};

#endif
