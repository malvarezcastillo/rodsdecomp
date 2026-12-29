local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 1.78,
  Y = 0,
  Z = 0.8,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -0.796875,
  Y = 0.001709,
  Z = -0.122314
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -10.15,
  Y = 0.0078,
  Z = 11.24
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.FixNpcInfo[local1] = {
  ID = 0,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/quest/bar_00_pro.lbn",
  X = -1.1079,
  Y = 0.0078,
  Z = -0.35
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 33,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/sub00/sub_0004f.lbn",
  X = -0.5515,
  Y = 0.0078,
  Z = -1.2249,
  Rot = 1
}
if GetGameProgress() == 206 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 53,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/pro_eventnpc_00.lbn",
    X = -0.218,
    Y = 0.0078,
    Z = -0.63,
    Rot = 1
  }
end
if CheckGameFlag(756) == true and CheckGameFlag(758) == true and CheckGameFlag(759) == true and CheckGameFlag(760) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 37,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0036i.lbn",
    X = 1.69921,
    Y = 0.0078,
    Z = -0.0773,
    Rot = 0
  }
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 59,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0036k.lbn",
    X = 1.7992100000000002,
    Y = 0.0078,
    Z = 0.022700000000000012,
    Rot = 0
  }
end
if CheckGameFlag(951) == true and CheckGameFlag(952) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 7,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0047h.lbn",
    X = 1.15,
    Y = 0.0078,
    Z = -0.548,
    Rot = 0
  }
end
if CheckGameFlag(529) == true and CheckGameFlag(530) == true and CheckGameFlag(532) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 27,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0018e.lbn",
    X = 1.15,
    Y = 0.0078,
    Z = -0.548,
    Rot = 0
  }
end
if CheckGameFlag(999) == true and CheckGameFlag(997) == false and SearchPartyMember(3) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 100,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub02/sub_0053a.lbn",
    X = 0.2546,
    Y = 0.0078,
    Z = -0.4521,
    Rot = 0
  }
end
if CheckGameFlag(1901) == true and CheckGameFlag(1903) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 10,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub00/sub_0005b.lbn",
    X = 0.789355,
    Y = 0.0078,
    Z = -0.563477
  }
end
if GetGameProgress() >= 400 and CheckGameFlag(330) == true and GetGameProgress() <= 411 or GetGameProgress() >= 413 and GetGameProgress() <= 417 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 96,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/event/pro_eventnpc_02.lbn",
    X = -0.55,
    Y = 0.0078,
    Z = -0.3,
    Rot = 3
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 205 then
  RegistFieldStartScript("/script/event/evt_0210.lbn")
elseif GetGameProgress() == 207 then
  RegistFieldStartScript("/script/event/evt_0213.lbn")
elseif GetGameProgress() == 300 and CheckGameFlag(1901) == true and CheckGameFlag(1902) == false then
  RegistFieldStartScript("/script/sub00/sub_0005b.lbn")
elseif GetGameProgress() == 400 and CheckGameFlag(330) == false then
  RegistFieldStartScript("/script/event/evt_0420.lbn")
elseif GetGameProgress() == 412 then
  RegistFieldStartScript("/script/event/evt_0450.lbn")
elseif GetGameProgress() == 418 then
  RegistFieldStartScript("/script/event/evt_0459.lbn")
end
if GetGameProgress() == 803 then
  SetFieldBgmNo(14)
elseif GetGameProgress() == 413 then
  SetFieldBgmNo(14)
else
  SetFieldBgmNo(2)
end
