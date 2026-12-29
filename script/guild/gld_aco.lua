if GetJob(0) == 4 then
  ChangeScript("/script/guild/gld_jobchg_pre.lbn")
  return
elseif GetJob(0) == 11 then
  ChangeScript("/script/guild/gld_limit_pre.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_aco.lbn")
  return
end
