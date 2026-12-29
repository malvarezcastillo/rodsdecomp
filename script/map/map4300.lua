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
  X = 1.14,
  Y = 0,
  Z = 1.13,
  Radius = 0.2,
  Action = 1,
  MapType = 92,
  MapNo = 0,
  PosNo = 0
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -1.04,
  Y = 0.31,
  Z = 0.35,
  Radius = 0.2,
  Action = 1,
  MapType = 43,
  MapNo = 1,
  PosNo = 1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.35,
  Y = 0.0078,
  Z = 0.45
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -0.0359,
  Y = 0.0078,
  Z = 1.0341
}
MapInfo.PosNum = local1
local1 = 0
if GetGameProgress() >= 400 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 3,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/mes_tower_npc2.lbn",
    X = 0.709,
    Y = 0.0078,
    Z = -0.5129,
    Rot = 1
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 1,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/town_pro_hotel.lbn",
  X = -0.05,
  Y = 0.0078,
  Z = -0.14379999999999998,
  Rot = 1
}
if CheckGameFlag(756) == true and CheckGameFlag(758) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 42,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0036g.lbn",
    X = 0.50293,
    Y = 0.0078,
    Z = 0.37524,
    Rot = 1
  }
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 59,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0036k.lbn",
    X = 0.60293,
    Y = 0.0078,
    Z = 0.47524,
    Rot = 1
  }
end
if CheckGameFlag(1327) == true and CheckGameFlag(1330) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 9,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0057a.lbn",
    X = 0.9138,
    Y = 0.0078,
    Z = -0.7939
  }
end
if GetGameProgress() >= 1400 and CheckGameFlag(1333) == true and CheckGameFlag(1335) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 15,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0064d.lbn",
    X = 0.0208,
    Y = 0.0078,
    Z = 1.0239
  }
end
if CheckGameFlag(1235) == true and CheckGameFlag(1236) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 89,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub02/sub_0065b.lbn",
    X = 1.027832,
    Y = 0.0078,
    Z = 0.06713
  }
end
if GetGameProgress() >= 500 and CheckGameFlag(771) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 90,
    Size = 2,
    Attr = 3,
    ScriptName = "/script/sub01/sub_0037a.lbn",
    X = 1.5,
    Y = 0.0078,
    Z = 0.15
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 502 then
  RegistFieldStartScript("/script/event/evt_0511.lbn")
elseif CheckGameFlag(1889) == true and CheckGameFlag(1887) == false then
  RegistFieldStartScript("/script/sub04/sub_0094e.lbn")
end
SetFieldBgmNo(2)
