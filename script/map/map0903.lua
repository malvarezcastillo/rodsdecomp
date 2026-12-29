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
  Type = 0,
  X = 13.021,
  Y = 0.0078,
  Z = -14.1707,
  Radius = 0.2,
  Action = 1,
  MapType = 8,
  MapNo = 2,
  PosNo = 4
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 8.1094,
  Y = 0.0078,
  Z = -10.165,
  Radius = 0.2,
  Action = 1,
  MapType = 9,
  MapNo = 2,
  PosNo = 7
}
local local2 = GetRand(0, 3)
if local2 == 0 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 11.9978,
    Y = 0.0078,
    Z = -7.8594,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 8,
    PosNo = 13
  }
elseif local2 == 1 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 11.9978,
    Y = 0.0078,
    Z = -7.8594,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 9,
    PosNo = 14
  }
elseif local2 == 2 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 11.9978,
    Y = 0.0078,
    Z = -7.8594,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 10,
    PosNo = 15
  }
elseif local2 == 3 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 11.9978,
    Y = 0.0078,
    Z = -7.8594,
    Radius = 0.2,
    Action = 1,
    MapType = 9,
    MapNo = 11,
    PosNo = 16
  }
end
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.07,
  Y = 0.0078,
  Z = 16.57
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -11,
  Y = 0.0078,
  Z = -8.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.15,
  Y = 0.0078,
  Z = -11
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3.1,
  Y = 0.0078,
  Z = -11
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 12,
  Y = 0.0078,
  Z = -10.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -10,
  Y = 0.0078,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -4.6,
  Y = 0.0078,
  Z = -3.2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.8,
  Y = 0.0078,
  Z = -3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 12.6,
  Y = 0.0078,
  Z = -3.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -12,
  Y = 0.0078,
  Z = 4.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -4,
  Y = 0.0078,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2.3,
  Y = 0.0078,
  Z = 5.8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 11.2,
  Y = 0.0078,
  Z = 3.6
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -11,
  Y = 0.0078,
  Z = 12.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -5.3,
  Y = 0.0078,
  Z = 10.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 4,
  Y = 0.0078,
  Z = 13.7
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 11.8,
  Y = 0.0078,
  Z = 10.5
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(191) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre0903.lbn",
    X = 11.893555,
    Y = 0.0078,
    Z = -11.928223
  }
end
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 901 and CheckGameFlag(1907) == false then
  RegistFieldStartScript("/script/sub00/sub_0008c.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(5)
