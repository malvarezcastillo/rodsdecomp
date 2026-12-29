local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
if GetGameProgress() >= 800 then
  MapInfo.PopPos = {}
  MapInfo.PopEnmInfo = {}
  MapInfo.PopAreaInfo = {}
end
MapInfo.Camera.X0 = 1000
MapInfo.Camera.Z0 = -7
MapInfo.Camera.X1 = 14.95
MapInfo.Camera.Z1 = 1000
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 14.9,
  Y0 = -2,
  Z0 = 0,
  X1 = 14.7,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 22,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 14.9,
  Y0 = -2,
  Z0 = -7,
  X1 = 14.7,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 22,
  MapNo = 2,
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.0115,
  Y = 0.0078,
  Z = 0.8169
}
MapInfo.PosNum = local1
if GetGameProgress() >= 800 then
  local1 = 1
  MapInfo.PopPos[local1] = {
    X = 17.9536,
    Y = 0.0078,
    Z = -1.7727
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 17.9536,
    Y = 0.0078,
    Z = -4.3105
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 32}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 35}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 2
  MapInfo.PopTime = 8
end
SetFieldBgmNo(8)
