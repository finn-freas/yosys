#include "kernel/attributes/transfer.h"

YOSYS_NAMESPACE_BEGIN

static bool same_pools(AttrTarget target, AttrSource source)
{
	return source.owner->design == target.owner->design;
}

static SrcRef src_in_target_pool(AttrTarget target, AttrSource source)
{
	if (same_pools(target, source))
		return source.object->attributes.get_src();
	return target.owner->srcs().copy_from(source.owner->srcs(), source.object->attributes.get_src());
}

void transfer_specialized(AttrTarget target, AttrSource source)
{
	target.object->attributes.set_src(src_in_target_pool(target, source));
}

void transfer_attributes(AttrTarget target, AttrSource source)
{
	RTLIL::copy_attr_dict(RTLIL::PlainAttributeAccess::of(target.object->attributes), RTLIL::PlainAttributeAccess::of(source.object->attributes), source.owner->design, target.owner->design);
	transfer_specialized(target, source);
}

void absorb_specialized(AttrTarget target, AttrSource source)
{
	SrcRef merged = target.owner->srcs().merge(target.object->attributes.get_src(), src_in_target_pool(target, source));
	if (merged != SrcRef::Null)
		target.object->attributes.set_src(merged);
}

void absorb_attributes(AttrTarget target, AttrSource source)
{
	absorb_specialized(target, source);
}

void fill_specialized(AttrTarget target, AttrSource source)
{
	if (!target.object->attributes.has_src())
		target.object->attributes.set_src(src_in_target_pool(target, source));
}

void fill_attributes(AttrTarget target, AttrSource source)
{
	auto &plain = RTLIL::PlainAttributeAccess::of(target.object->attributes);
	for (auto &[id, value] : RTLIL::PlainAttributeAccess::of(source.object->attributes)) {
		RTLIL::IdString target_id = same_pools(target, source) ? id : target.owner->twines().copy_from(source.owner->twines(), id);
		plain.emplace(target_id, value);
	}
	fill_specialized(target, source);
}

void slice_specialized(AttrTarget part, AttrSource whole, const std::vector<int> &)
{
	part.object->attributes.set_src(src_in_target_pool(part, whole));
}

void slice_attributes(AttrTarget part, AttrSource whole, const std::vector<int> &bits)
{
	slice_specialized(part, whole, bits);
}

YOSYS_NAMESPACE_END
