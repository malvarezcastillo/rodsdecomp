local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -4.1
MapInfo.Camera.Z0 = -12.2
MapInfo.Camera.X1 = 4.1
MapInfo.Camera.Z1 = -3.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.2,
  Y0 = 0,
  Z0 = -12,
  X1 = -4.4,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 15,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.2,
  Y0 = 0,
  Z0 = -12,
  X1 = 4.4,
  Y1 = 2,
  Z1 = -4,
  Action = 0,
  MapType = 15,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = 0,
  Z0 = -3.8,
  X1 = 4,
  Y1 = 2,
  Z1 = -3.6,
  Action = 0,
  MapType = 15,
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
local1 = 1
MapInfo.PopPos[local1] = {
  X = 2.0513,
  Y = 0.0078,
  Z = -8.97
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.304,
  Y = 0.0078,
  Z = -9.7969
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.7139,
  Y = 0.0078,
  Z = -9.2329
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.2964,
  Y = 0.5078,
  Z = -7.2178
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.6174,
  Y = 0.5078,
  Z = -7.4058
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 42}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 37}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 12
SetFieldBgmNo(6)
