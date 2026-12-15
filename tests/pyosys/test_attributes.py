from pyosys import libyosys as ys

d = ys.Design()
m = d.addModule("\\top")
w = m.addWire("\\data", 4)

w.attributes["\\src"] = ys.Const("top.v:1.1-1.5")
assert w.attributes.has_src()
assert w.srcs().str(w.attributes.src()) == "top.v:1.1-1.5"
assert w.attributes["\\src"].decode_string() == "top.v:1.1-1.5"
assert w.get_string_attribute("\\src") == "top.v:1.1-1.5"

w.set_bool_attribute("\\keep")
assert w.get_bool_attribute("\\keep")
assert not w.get_bool_attribute("\\missing")
assert len(w.attributes) == 2
assert {str(name) for name in w.attributes} == {"\\src", "\\keep"}
assert {str(name): value.as_bool() for name, value in w.attributes.items()}["\\keep"]
assert len(w.attributes.keys()) == len(w.attributes.values()) == 2
assert w.attributes.get("\\missing") is None

del w.attributes["\\src"]
assert not w.attributes.has_src()
assert "\\src" not in w.attributes
for missing in (lambda: w.attributes["\\src"], lambda: w.attributes.__delitem__("\\src")):
	try:
		missing()
		assert False, "expected KeyError"
	except KeyError:
		pass

w.attributes = {"\\src": ys.Const("top.v:2.1-2.5"), "\\note": ys.Const("a|b")}
assert w.srcs().str(w.attributes.src()) == "top.v:2.1-2.5"
assert not w.has_attribute("\\keep")
assert set(w.get_strpool_attribute("\\note")) == {"a", "b"}
w.attributes = {}
assert not w.attributes.has_src() and len(w.attributes) == 0

w.set_string_attribute("\\note", "x")
w.set_string_attribute("\\note", "")
assert not w.has_attribute("\\note")
w.set_intvec_attribute("\\vec", [1, -2, 3])
assert w.get_string_attribute("\\vec") == "1 -2 3"
assert list(w.get_intvec_attribute("\\vec")) == [1, -2, 3]

c = m.addCell("\\u_child", "\\child")
c.setParam("\\WIDTH", ys.Const(7, 8))
assert c.parameters["\\WIDTH"].as_int() == 7
assert "\\WIDTH" in c.parameters and len(c.parameters) == 1
del c.parameters["\\WIDTH"]
assert not c.hasParam("\\WIDTH")
