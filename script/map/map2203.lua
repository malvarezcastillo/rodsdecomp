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
MapInfo.Camera.Z0 = -5.1
MapInfo.Camera.X1 = 7
MapInfo.Camera.Z1 = 5.1
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -10,
  Y0 = -2,
  Z0 = -5,
  X1 = -12.5,
  Y1 = 2,
  Z1 = -5.2,
  Action = 0,
  MapType = 22,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -10,
  Y0 = -2,
  Z0 = 5.2,
  X1 = -12.5,
  Y1 = 2,
  Z1 = 5.4,
  Action = 0,
  MapType = 22,
  MapNo = 6,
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
    X = -11.0208,
    Y = 0.0078,
    Z = -3.2183
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -11.0208,
    Y = 0.0078,
    Z = 2.7974
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = -13.3647,
    Y = 0.0078,
    Z = -1.3223
  }
  local1 = local1 + 1
  MapInfo.PopPos[local1] = {
    X = 8.571,
    Y = 0.0078,
    Z = -1.0403
  }
  MapInfo.PopPosNum = local1
  local1 = 1
  MapInfo.PopEnmInfo[local1] = {ID = 32}
  local1 = local1 + 1
  MapInfo.PopEnmInfo[local1] = {ID = 15}
  MapInfo.PopEnmNum = local1
  MapInfo.PopNum = 3
  MapInfo.PopTime = 8
end
SetFieldBgmNo(8)
