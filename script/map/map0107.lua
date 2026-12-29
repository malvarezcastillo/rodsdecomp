local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -1000
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 1000
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.2,
  Y0 = -2,
  Z0 = 6,
  X1 = -8.4,
  Y1 = 2,
  Z1 = 18,
  Action = 0,
  MapType = 1,
  MapNo = 6,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.2,
  Y0 = -2,
  Z0 = 6,
  X1 = 6.4,
  Y1 = 2,
  Z1 = 18,
  Action = 0,
  MapType = 1,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = 5.8,
  X1 = 6,
  Y1 = 2,
  Z1 = 5.6,
  Action = 0,
  MapType = 1,
  MapNo = 4,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
if GetGameProgress() == 405 then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 12,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/evt_0409.lbn",
    X = 0,
    Y = 0.0078,
    Z = 7
  }
end
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 42,
  Size = 2,
  Attr = 2,
  ScriptName = "/script/event/morrocc-town_01.lbn",
  X = -0.7334,
  Y = 0.0078,
  Z = 12.0242,
  Rot = 1
}
if CheckGameFlag(773) == true and CheckGameFlag(772) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 9,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub01/sub_0037h.lbn",
    X = -1.5,
    Y = 0.0078,
    Z = 6.5,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 405 then
  RegistFieldStartScript("/script/event/evt_0409.lbn")
end
if CheckGameFlag(638) == true and CheckGameFlag(639) == false then
  SetFieldBgmNo(-1)
else
  SetFieldBgmNo(2)
end
