#include "kernel/attributes/import_export.h"
#include "kernel/utils.h"

YOSYS_NAMESPACE_BEGIN

static void import_src(AttrTarget target, const RTLIL::Const &value)
{
	if (!value.empty() && !(value.flags & RTLIL::CONST_FLAG_STRING))
		log_error("Attribute `src' must be a string.\n");
	target.object->set_src(target.owner->srcs().add_parsed(value.decode_string()));
}

void import_attribute(AttrTarget target, RTLIL::IdString id, const RTLIL::Const &value)
{
	if (id == ID::src)
		import_src(target, value);
	else
		RTLIL::PlainAttributeAccess::of(target.object->attributes)[id] = value;
}

void import_attributes(AttrTarget target, dict<RTLIL::IdString, RTLIL::Const> attributes)
{
	auto &plain = RTLIL::PlainAttributeAccess::of(target.object->attributes);
	target.object->set_src(SrcRef::Null);
	if (!attributes.count(ID::src)) {
		plain = std::move(attributes);
		return;
	}
	plain.clear();
	plain.reserve(attributes.size());
	for (auto &[id, value] : reversed(attributes))
		import_attribute(target, id, value);
}

void remove_attribute(AttrTarget target, RTLIL::IdString id)
{
	if (id == ID::src)
		target.object->set_src(SrcRef::Null);
	else
		RTLIL::PlainAttributeAccess::of(target.object->attributes).erase(id);
}

std::optional<RTLIL::Const> export_attribute(AttrSource source, RTLIL::IdString id)
{
	if (id == ID::src) {
		if (!source.object->has_src())
			return std::nullopt;
		return RTLIL::Const(source.owner->srcs().str(source.object->src()));
	}
	const auto &plain = RTLIL::PlainAttributeAccess::of(source.object->attributes);
	auto it = plain.find(id);
	if (it == plain.end())
		return std::nullopt;
	return it->second;
}

ExportedAttributes::ExportedAttributes(AttrSource source)
{
	for (RTLIL::IdString id : RTLIL::specialized_attributes)
		if (std::optional<RTLIL::Const> value = export_attribute(source, id))
			specialized_values.emplace_back(id, std::move(*value));
	entries.reserve(specialized_values.size() + source.object->attributes.size());
	for (auto &[id, value] : specialized_values)
		entries.push_back({id, value});
	for (auto &[id, value] : source.object->attributes)
		entries.push_back({id, value});
}

dict<RTLIL::IdString, RTLIL::Const> ExportedAttributes::to_dict() const
{
	dict<RTLIL::IdString, RTLIL::Const> result;
	for (auto &[name, value] : reversed(entries))
		result.emplace(name, value);
	return result;
}

YOSYS_NAMESPACE_END
