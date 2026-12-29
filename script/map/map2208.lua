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
MapInfo.Camera.X0 = 4.95
MapInfo.Camera.Z0 = 5.9
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.7,
  Y0 = -2,
  Z0 = 11,
  X1 = 4.9,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 22,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9,
  Y0 = -2,
  Z0 = 6,
  X1 = 13,
  Y1 = 2,
  Z1 = 5.8,
  Action = 0,
  MapType = 22,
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
    X = 8.6482,
    Y = 0.0078,
    Z = 10.7287
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 11.186,
    Y = 0.0078,
    Z = 10.7285
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 11.186,
    Y = 0.0078,
    Z = 8.3787
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 8.8362,
    Y = 0.0078,
    Z = 8.3787
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 32}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 35}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 3
  MapInfo.PopTime = 8
end
SetFieldBgmNo(8)
