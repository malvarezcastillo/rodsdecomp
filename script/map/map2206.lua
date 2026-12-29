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
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = 4.9
MapInfo.Camera.X1 = -4.95
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -10,
  Y0 = -2,
  Z0 = 5,
  X1 = -12.5,
  Y1 = 2,
  Z1 = 4.8,
  Action = 0,
  MapType = 22,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.7,
  Y0 = -2,
  Z0 = 11,
  X1 = -4.9,
  Y1 = 2,
  Z1 = 14,
  Action = 0,
  MapType = 22,
  MapNo = 7,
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
    X = -10.4985,
    Y = 0.0078,
    Z = 9.5347
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -10.4985,
    Y = 0.0078,
    Z = 12.2605
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -7.4907,
    Y = 0.0078,
    Z = 8.7827
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -7.4907,
    Y = 0.0078,
    Z = 11.4146
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 15}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 20}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 3
  MapInfo.PopTime = 10
end
SetFieldBgmNo(8)
