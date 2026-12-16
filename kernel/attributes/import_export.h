#ifndef YOSYS_ATTRIBUTES_IMPORT_EXPORT_H
#define YOSYS_ATTRIBUTES_IMPORT_EXPORT_H

#include "kernel/attributes/target.h"

#include <optional>

YOSYS_NAMESPACE_BEGIN

namespace AttrImport {
	void one(AttrTarget target, RTLIL::IdString id, const RTLIL::Const &value);
	void all(AttrTarget target, dict<RTLIL::IdString, RTLIL::Const> attributes);
	void remove(AttrTarget target, RTLIL::IdString id);
}

namespace AttrExport {
	std::optional<RTLIL::Const> one(AttrSource source, RTLIL::IdString id);

	class View
	{
	public:
		struct Entry {
			RTLIL::IdString name;
			const RTLIL::Const &value;
		};

		View(AttrSource source);
		View(const View &) = delete;
		View &operator=(const View &) = delete;

		std::vector<Entry>::const_iterator begin() const { return entries.begin(); }
		std::vector<Entry>::const_iterator end() const { return entries.end(); }
		int size() const { return GetSize(entries); }
		dict<RTLIL::IdString, RTLIL::Const> to_dict() const;

	private:
		std::vector<std::pair<RTLIL::IdString, RTLIL::Const>> specialized_values;
		std::vector<Entry> entries;
	};

	inline View all(AttrSource source) { return View(source); }
}

pool<std::string> decode_strpool(const RTLIL::Const &value);
std::vector<int> decode_intvec(const RTLIL::Const &value);
RTLIL::Const encode_intvec(const std::vector<int> &data);

YOSYS_NAMESPACE_END

#endif
