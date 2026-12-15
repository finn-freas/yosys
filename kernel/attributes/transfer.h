#ifndef YOSYS_ATTRIBUTES_TRANSFER_H
#define YOSYS_ATTRIBUTES_TRANSFER_H

#include "kernel/attributes/target.h"

YOSYS_NAMESPACE_BEGIN

void transfer_specialized(AttrTarget target, AttrSource source);
void transfer_attributes(AttrTarget target, AttrSource source);
void absorb_specialized(AttrTarget target, AttrSource source);
void absorb_attributes(AttrTarget target, AttrSource source);
void fill_specialized(AttrTarget target, AttrSource source);
void fill_attributes(AttrTarget target, AttrSource source);
void slice_specialized(AttrTarget part, AttrSource whole, const std::vector<int> &bits);
void slice_attributes(AttrTarget part, AttrSource whole, const std::vector<int> &bits);

YOSYS_NAMESPACE_END

#endif
