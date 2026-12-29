local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -20.5
MapInfo.Camera.Z0 = 8.2
MapInfo.Camera.X1 = -4.5
MapInfo.Camera.Z1 = 18
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -20.5,
  Y0 = -2,
  Z0 = 8.3,
  X1 = -4.5,
  Y1 = 2,
  Z1 = 8.1,
  Action = 0,
  MapType = 8,
  MapNo = 1,
  PosNo = -1
}
if GetGameProgress() >= 901 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -13.07,
    Y = 0.0078,
    Z = 17.17,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 3,
    PosNo = 3
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -15,
  Y = 0.2,
  Z = 11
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 13.021,
  Y = 0.0078,
  Z = -13.5707
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(114) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre0802.lbn",
    X = -6.0485,
    Y = 0.0078,
    Z = 13.8515
  }
end
if CheckGameFlag(1843) == true and CheckGameFlag(1845) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 35,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0090k.lbn",
    X = -12.579102,
    Y = 0.0078,
    Z = 16.322754,
    Rot = 3
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -16.6543,
  Y = 0.0078,
  Z = 11.0894
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -12.7632,
  Y = 0.0078,
  Z = 13.1106
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -8.8306,
  Y = 0.0078,
  Z = 11.0261
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.5085,
  Y = 0.0078,
  Z = 13.2571
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 59}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 28}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 36}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 3}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 2
if GetGameProgress() == 901 and CheckGameFlag(1906) == false then
  RegistFieldStartScript("/script/sub00/sub_0008b.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
