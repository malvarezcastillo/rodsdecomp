if GetJob(0) == 0 then
  ChangeScript("/script/guild/gld_jobchg_dld.lbn")
  return
elseif GetJob(0) == 16 then
  ChangeScript("/script/guild/gld_limit_dld.lbn")
  return
else
  ChangeScript("/script/guild/gld_jobchg_dld2.lbn")
  return
end
