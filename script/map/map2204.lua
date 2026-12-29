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
MapInfo.Camera.X0 = 15.05
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 6.95
MapInfo.Camera.Z1 = 6.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9,
  Y0 = -2,
  Z0 = 6.4,
  X1 = 13,
  Y1 = 2,
  Z1 = 6.2,
  Action = 0,
  MapType = 22,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.9,
  Y0 = -2,
  Z0 = 0,
  X1 = 6.7,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 22,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 15.1,
  Y0 = -2,
  Z0 = 0,
  X1 = 15.3,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 22,
  MapNo = 5,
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
    X = 10.9041,
    Y = 0.0078,
    Z = 3.397
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 10.9041,
    Y = 0.0078,
    Z = 0.7651
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 8.3662,
    Y = 0.0078,
    Z = -0.8328
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 14.0059,
    Y = 0.0078,
    Z = -0.8328
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 22}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 2
  MapInfo.PopTime = 8
end
SetFieldBgmNo(8)
