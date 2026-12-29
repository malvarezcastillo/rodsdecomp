local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 4
MapInfo.Camera.Z0 = -12
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = -4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.9,
  Y0 = -2,
  Z0 = -11,
  X1 = 3.7,
  Y1 = 0.2,
  Z1 = -9,
  Action = 0,
  MapType = 14,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.9,
  Y0 = 0.3,
  Z0 = -9,
  X1 = 3.7,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 14,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 10,
  Y0 = -2,
  Z0 = -3.9,
  X1 = 7,
  Y1 = 0.2,
  Z1 = -3.7,
  Action = 0,
  MapType = 14,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8,
  Y0 = 0.3,
  Z0 = -3.9,
  X1 = 6,
  Y1 = 2,
  Z1 = -3.7,
  Action = 0,
  MapType = 14,
  MapNo = 5,
  PosNo = -1
}
if CheckGameFlag(1919) == true then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 7.3,
    Y = 0.0078,
    Z = -10.3,
    Radius = 0.2,
    Action = 1,
    MapType = 79,
    MapNo = 5,
    PosNo = 3
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 7.3,
  Y = 0.0078,
  Z = -9.700000000000001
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
  X = 0.5,
  Y = 0.0078,
  Z = 2.9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 7.3,
  Y = 0.0078,
  Z = -9.700000000000001
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 6.5164,
  Y = 0.0078,
  Z = -9.7185
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.5056,
  Y = 0.0078,
  Z = -8.833
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.3723,
  Y = 0.0078,
  Z = -6.9324
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 7.3223,
  Y = 0.5078,
  Z = -6.8232
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 23}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 41}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
if CheckGameFlag(1918) == true and CheckGameFlag(1919) == false then
  RegistFieldStartScript("/script/sub01/sub_0031f.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
